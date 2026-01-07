// FULL NAME: Vaibhav Saini
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdbool.h> 

//accept up to 16 command-line arguments
#define MAXARG 16

//allow up to 64 environment variables
#define MAXENV 64

//keep the last 500 commands in history
#define HISTSIZE 500

//accept up to 1024 bytes in one command
#define MAXLINE 1024

static char **parseCmd(char cmdLine[]) {
  char **cmdArg, *ptr;
  int i;

  //(MAXARG + 1) because the list must be terminated by a NULL ptr
  cmdArg = (char **) malloc(sizeof(char *) * (MAXARG + 1));
  if (cmdArg == NULL) {
    perror("parseCmd: cmdArg is NULL");
    exit(1);
  }
  for (i = 0; i <= MAXARG; i++) //note the equality
    cmdArg[i] = NULL;
  i = 0;
  ptr = strsep(&cmdLine, " ");
  while (ptr != NULL) {
    // (strlen(ptr) + 1)
    cmdArg[i] = (char *) malloc(sizeof(char) * (strlen(ptr) + 1));
    if (cmdArg[i] == NULL) {
      perror("parseCmd: cmdArg[i] is NULL");
      exit(1);
    }
    strcpy(cmdArg[ i++ ], ptr);
    if (i == MAXARG)
      break;
    ptr = strsep(&cmdLine, " ");
  }
  return(cmdArg);
}

// FUNCTION CREATED BY ME
// Sets every string inside envArr to NULL.
void initializeEnv(char **envArr) {
  for (int i = 0; i < MAXENV; i++) {
    envArr[i] = NULL;
  }
}

// FUNCTION CREATED BY ME
// Frees every element inside envArr.
void freeEnv(char **envArr) {
  for (int i = 0; i < MAXENV; i++) {
    free(envArr[i]);
    envArr[i] = NULL;
  }
}

// FUNCTION CREATED BY ME
// Stores strings from envp to envArr.
void storeEnv(char **envArr, char **envp) {
  int k = 0;

  /* 
    We don't know how many environment variables there are.
    Thus, we will loop through envp using k, where
    k let's us know the size for env.
    Since env is an array of strings (which in itself are arrays),
    to store a string from envp to env, we have to allocate memory
    inside env[k] using malloc since the size can be different for
    each index. Only then do we copy the string from envp to env.
  */
 while (envp[k] != NULL) {
    // + 1 is used to store the null terminator as well.
    envArr[k] = malloc(strlen(envp[k]) + 1);

    // This initializes envArr properly to be modified later.
    envArr[k][0] = '\0';
    strcpy(envArr[k], envp[k]);
    k += 1;
 }

  // initializeEnv already ensures env[k] is NULL, but just in case
  // i'm setting env[k] null again here.
  envArr[k] = NULL;

  if (envArr == NULL) {
    printf("Memory allocation fail for storing environment variables.");
  }
}

// FUNCTION CREATED BY ME
// Prints the amount of environment variables stored out of MAXENV.
void printStorage(char **envArr) {
  int storageUsed = 0;

  for (int i = 0; i < MAXENV; i++) {
    if (envArr[i] != NULL) {
      storageUsed += 1;
    }
  }
  
  printf("Current env storage used: %d/%d\n", storageUsed, MAXENV);
}

// FUNCTION CREATED BY ME
// Prints each environment variable from envArr
// as (one var = value per line)
// E.g. 'SHELL=/bin/bash'
void env(char **envArr) {
  for (int i = 0; i < MAXENV; i++) {
    // Checks if there is an environment variable at this index.
    if (envArr[i] != NULL) {
      printf("%s\n", envArr[i]);
    }
  }

  // Prints the amount of environment variables out of MAXENV (64)
  printStorage(envArr);
}

// FUNCTION CREATED BY ME
// Very useful helper function to quickly get the index of an environment variable.
int getEnv_Index(char **envArr, char *env) {
  char tmpStr[MAXLINE], *myPath, *justPATH;

  for (int i = 0; i < MAXENV; i++) {
    // Checks if the index contains any environment variables.
    if (envArr[i] != NULL) {

      // envArr[i] is an environment variable.
      // E.g. 'SHELL=/bin'
      strcpy(tmpStr, envArr[i]);

      // Path. E.g. '/bin'
      myPath = tmpStr;

      // Value. E.g. 'SHELL'
      justPATH = strsep(&myPath, "=");

      // Checks if the current environment variable
      // value equals the parameter value.
      if (strcmp(justPATH, env) == 0) {
        return i;
      }
    }
  }

  // Could not find the index of the environment variable.
  return -1;
}

// FUNCTION CREATED BY ME
/* 
  When setEnv is called, two arguments are passed: value and path.
  Value is what stores the path. setEnv will check whether the value
  exists or not. Path is what we want to set in the environment variable's
  value.
  E.g.
    Full Environment Variable: 'SHELL=/bin'
    Value: 'SHELL'
    Path: '/bin'
  In other words, setEnv sets the environment variable by changing an existing variable's path
  to the new specificed path (the path the user entered when calling setEnv)
  If the variable does not exist, then the full environment variable (value=path) will
  be added at envArr[index].
*/
void setEnv(char **envArr, char *newVal, char *newPath) {
  // Edge case if a user only calls 'setenv'
  if (newVal == NULL || newPath == NULL) {
    printf("Input invalid. To properly run the command,\n"
            "Run 'setenv value path'\n");
    return;
  }
  // SOURCE USED PROVIDED BY THE PROFESSOR ON PROJECT INSTRUCTION:
  /*
    char tmpStr[1024], *myPath, *justPATH;
    strcpy(tmpStr, "PATH=/bin:/usr/bin:/usr/local/bin");
    myPath = tmpStr;
    justPATH = strsep(&myPath, "=");
  */
  
  char tmpStr[MAXLINE], *myPath, *justPATH, *newEnv;
  int newVal_Index = getEnv_Index(envArr, newVal);

  // Checks if the environment variable already exists
  if (newVal_Index != -1) {
    strcpy(tmpStr, envArr[newVal_Index]);
    myPath = tmpStr;
    justPATH = strsep(&myPath, "=");
    
    // SOURCE STARTS FOR STRING COMPARISON: https://www.geeksforgeeks.org/strcmp-in-c/
    if (strcmp(justPATH, newVal) == 0) {
      // SOURCE ENDS

      // Frees old environment variable value and path data.
      free(envArr[newVal_Index]);

      // 2 is for '=' and '\0'.
      envArr[newVal_Index] = malloc(strlen(newVal) + strlen(newPath) + 2);
      envArr[newVal_Index][0] = '\0';

      // SOURCE FOR STRING CONCATENATION: https://www.geeksforgeeks.org/concatenating-two-strings-in-c/
      strcat(envArr[newVal_Index], newVal);
      strcat(envArr[newVal_Index], "=");
      strcat(envArr[newVal_Index], newPath);
      // SOURCE ENDS
      
      printf("Sucessfully set environment variable: '%s'\n", envArr[newVal_Index]);
      printStorage(envArr);
      return;
    }
  } else {
    // Variable doesn't exist. We add path to a free spot.
    for (int i = 0; i < MAXENV; i++) {
      if (envArr[i] == NULL) {

        // 2 for '=' and '\0'
        envArr[i] = malloc(strlen(newVal) + strlen(newPath) + 2);
        envArr[i][0] = '\0';

        strcat(envArr[i], newVal);
        strcat(envArr[i], "=");
        strcat(envArr[i], newPath);

        printf("Sucessfully set environment variable: '%s'\n", envArr[i]);
        printStorage(envArr);
        return;
      }
    }

    // NO FREE PATHS. CANNOT SET NEW PATH
    printf("Memory allocation is full. Please run 'env' to see available PATHs to replace or remove.\n");
    printStorage(envArr);
    return;
  }
}

// FUNCTION CREATED BY ME
// Removes an environment variable by freeing it's data.
void unsetEnv(char **envArr, char *newVar) {
  // Edge case if a user only runs 'unsetenv'
  if (newVar == NULL) {
    printf("Input invalid. To properly run the command,\n"
            "Run 'unsetenv value'\n");
    return;
  }

  char tmpStr[MAXLINE], *myPath, *justPATH, *newEnv;
  
  for (int i = 0; i < MAXENV; i++) {
    // Checks if an environment variable exists at this index
    if (envArr[i] != NULL) {

      strcpy(tmpStr, envArr[i]);

      // Environment variable envArr[i] path
      myPath = tmpStr;

      // Environment variable envArr[i] value
      justPATH = strsep(&myPath, "=");
      
      // SOURCE STARTS FOR STRING COMPARISON: https://www.geeksforgeeks.org/strcmp-in-c/
      if (strcmp(justPATH, newVar) == 0) {
        // SOURCE ENDS

        // Removes environment variable.
        free(envArr[i]);
        envArr[i] = NULL;

        // SOURCE FOR STRING CONCATENATION: https://www.geeksforgeeks.org/concatenating-two-strings-in-c/
        newEnv = strcat(newVar, "=");
        strcat(newEnv, myPath);
        // SOURCE ENDS

        printf("Sucessfully unset environment variable: '%s'\n", newEnv);
        printStorage(envArr);
        return;
      }
    }
  }

  printf("Could not unset: '%s'\nRun 'env' to check if the environment variable exists.\n", newVar);
  printStorage(envArr);
}

// FUNCTION CREATED BY ME
// Chnages 'PWD' path value to a different path.
void chDir(char **envArr, char *newDir) {
  // Checks if the user only typed 'cd' with no directory.
  // Changes 'PWD' path, and the current directory to 
  // 'HOME' path.
  if ((newDir == NULL) || (strcmp(newDir, "") == 0)) {
      char tmpStr[MAXLINE], *myPath, *justPATH, *newEnv;

      // Index of the 'HOME' environment variable.
      int HOME_Index = getEnv_Index(envArr, "HOME");

      // If HOME_Index equals 1, it means it does not exist.
      // If envArr[HOME_Index] equals NULL, it means it does not exist.
      if (HOME_Index != -1 && envArr[HOME_Index] != NULL) {
        strcpy(tmpStr, envArr[HOME_Index]);

        // 'HOME' path.
        myPath = tmpStr;

        // 'HOME' value.
        justPATH = strsep(&myPath, "=");
        
        // Current directory to print.
        char currDir[MAXLINE];

        setEnv(envArr, "PWD", myPath);
        printf("Successfully changed current directory to: '%s'\n", getcwd(currDir, MAXLINE));
        printf("Sucessfully changed 'PWD' path to: '%s'\n", myPath);
        
      } else {
        // Error case if 'HOME' environment variable does not exist,
        // or an issue arised when accessing it.
        printf("Error accessing 'HOME' environment variable.\nPlease run 'env' to confirm 'HOME' exists.");
        return;
      }
    } else {
        // Case for if the user inputed an directory.
        // E.g. 'cd /bin'

        // Current directory
        char currDir[MAXLINE];

        // Changes 'PWD' path to the input directory.
        setEnv(envArr, "PWD", newDir);

        // Success print statements.
        printf("Successfully changed current directory to: '%s'\n", getcwd(currDir, MAXLINE));
        printf("Successfully changed 'PWD' path to: '%s'\n", newDir);
    }
}

// FUNCTION CREATED BY ME
// Creates the history arr with 500 pointers to strings of size 1024.
void initializeHistory (char **historyArr) {
  for (int i = 0; i < HISTSIZE; i++) {
    // Each command has a max length of 1024
    historyArr[i] = malloc(MAXLINE);

    // Initializes the array properly.
    historyArr[i][0] = '\0';
  }
}

// FUNCTION CREATED BY ME
// Frees every element inside historyArr.
void freeHistory(char **historyArr) {
  for (int i = 0; i < HISTSIZE; i++) {
    free(historyArr[i]);
    historyArr[i] = NULL;
  }
}

// FUNCTION CREATED BY ME
// Stores a command inside historyArr, and updates the array's index
// to store the next command.
// Index resets at zero once it reaches 500, to store the next
// recent 500 commands.
void historyCount(char **historyArr, int *pHistIndex, char *command) {
  if (*pHistIndex < 500) {
    strcpy(historyArr[*pHistIndex], command);
    *pHistIndex += 1;
    return;
  }
  
  // If the command history array storage reaches 500, the index
  // resets to 0, to store the next recent 500 commands.
  *pHistIndex = 0;
}

// FUNCTION CREATED BY ME
// Prints the last 500 commands.
void history(char **historyArr, int *pHistIndex) {
  for (int i = 0; i < *pHistIndex; i++) {
    printf("%s\n", historyArr[i]);
  }
}

int main(int argc, char *argv[], char *envp[]) {
  // Stores 500 strings of size 1024.
  char *historyArr[HISTSIZE];

  // Initializes each command inside history array to NULL.
  initializeHistory(historyArr);

  // Keeps track of how many command arguments have been called.
  int historyIndex = 0;

  // Pointer to store historyIndex. Used to change it's value between function calls.
  int *pHistIndex = NULL;
  pHistIndex = &historyIndex;

  // Array to store user's environment variables locally.
  char *envArr[MAXENV];
  
  // Initializes environment variables to NULL.
  initializeEnv(envArr);

  // Stores the user's environment variables locally.
  // From here on out, envp is unused.
  storeEnv(envArr, envp);

  char cmdLine[MAXLINE], **cmdArg;
  int status, i, debug;
  pid_t pid;

  debug = 1;
  i = 1;
  while (i < argc) {
    if (! strcmp(argv[i], "-d") )
      debug = 1;
    i++;
  }
  while (( 1 )) {
    printf("bsh> ");                      //prompt
    fgets(cmdLine, MAXLINE, stdin);       //get a line from keyboard
    cmdLine[strlen(cmdLine) - 1] = '\0';  //strip '\n'
    historyCount(historyArr, pHistIndex, cmdLine);

    cmdArg = parseCmd(cmdLine);
    if (debug) {
      i = 0;
      while (cmdArg[i] != NULL) {
	printf("\t%d (%s)\n", i, cmdArg[i]);
	i++;
      }
    }

    //built-in command exit
    if (strcmp(cmdArg[0], "exit") == 0) {
      if (debug)
	printf("exiting\n");
      break;
    }
    //built-in command env
    else if (strcmp(cmdArg[0], "env") == 0) {
      env(envArr);
    }
    //built-in command setenv
    else if (strcmp(cmdArg[0], "setenv") == 0) {
      setEnv(envArr, cmdArg[1], cmdArg[2]);
    }
    //built-in command unsetenv
    else if (strcmp(cmdArg[0], "unsetenv") == 0) {
      unsetEnv(envArr, cmdArg[1]);
    }
    //built-in command cd
    else if (strcmp(cmdArg[0], "cd") == 0) {
      chDir(envArr, cmdArg[1]);
    }
    //built-in command history
    else if (strcmp(cmdArg[0], "history") == 0) {
      history(historyArr, pHistIndex);
    }

    //clean up before running the next command
    i = 0;
    while (cmdArg[i] != NULL)
      free( cmdArg[i++] );
    free(cmdArg);
  }

  // Free memory inside arrays.
  freeEnv(envArr);
  freeHistory(historyArr);

  return 0;
}