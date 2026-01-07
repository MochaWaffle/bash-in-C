4/3/2025
- Fully implemented env command
    * Implemented initializeEnv to initialize envArr
    * Implemented storeEnv to store environment variables to envArr
    * Implemented env that prints the environment variables stored in envArr
- Added comments on functions I implemented (initializeEnv, storeEnv, env, setenv).
- Added comments for new variables I made, such as envArr.
- Started implementation for setenv function (Not fully working)
    * Included comments for this function as well.
    * Works for EXISTING variable
    * Does NOT work for NON-EXISTING variable with no free space (segmentation core dump)
    * Probably works for NON-EXISTING variable with free space (have not tested this yet)

4/4/2025
- Fully implemented setEnv (Works for all cases)
    * Works for replacing existing path
    * Works for replacing non-existing path
    * Prints whether setenv successfully worked or if the storage was full.
- Included printStorage function
    * Prints the total storage used for envArr (environment variable storage)
- Fully implemented unsetEnv
    * Successfully unsets and prints success statement if the environment variable exists
    * Prints failure statement if environment variable cannot be unset due to not existing.
- Implemented chDir
    * Originally used chdir alongside setEnv, but after talking to the professor, I realized
      not to use chdir
    * Updated version without using built-in chdir function
    * Works for any input directory
    * Unsure if chDir should work for any directory, or only directories
      that exist inside the environment variable array.
    * My idea is for an input directory, I should check if that path exists
      inside the environment variable array. To ensure relative path works,
      I can just remove './' from the input path, and in the environment
      array path's, when comparing.
- Refactored code by using helper functions
- Implemented history
    * Currently not working
    * Working on its pointers and updating the index correctly
- So far everything works except for history. I'll look into chDir again after
  'history' is fully implemented.
- Changing between array pointer types for history function
- Changed *historyArr[HISTSIZE][MAXLINE] to historyArr[HISTSIZE]
- Initialize every command inside historyArr to NULL
- Error whenever historyCount is called. Probably due to loop inside historyArr.
- I'm going to go back to using *historyArr[HISTSIZE][MAXLINE] otherwise I'll have to use malloc and free them.
- Nevermind, I'll return to using *historyArr[HISTSIZE]. I find it easier this way.
- history
    * Successfully prints each commands chronologically
    * Only prints command function name, not full command with arguments
- Implemented freeHistory and freeEnv helper functions to free their memory
- history
    * Stores only valid commands including missing parameters
    * Going to change history to store everything, since assignment
      says to store the last 500 commands, not specific commands.
      (Makes creating the history project easier).
      Before, I was trying to store only valid commands.
    * Removed cmdLineCopy variable
- history
    * Stores every recent 500 commands.
    * setenv and unsetenv prints an error if the user calls the function with a missing
      parameter.
NOTE: So far, all the required tasks run.

4/8/2025
- Comments: 
    * Included additional comments for functions created by me.
- Removed minux template codes that was provided by the professor.
  (Professor said to remove those template codes for the final bsh code, which I did.)
- Finished bsh.c program + ran make