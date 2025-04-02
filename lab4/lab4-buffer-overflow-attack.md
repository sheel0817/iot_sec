
# Lab4: Buffer overflow attack

## 4.1 Demonstrate the attack

1. Set up a project and add vulnerable.c as the project source (can start with helloworld example).
2. Build and test. You should see test messages printed.
3. Replicate the attack walkthrough steps as demonstrated in lecture4 materials. Modify the example in case your setup has different memory layout (check all important addresses during the attack preparation steps!!!) Document the following:
	- address of the adminMode variable
	- top of stack address when in vulnerable function
		- If your top of stack happens to end with 0x00, you need to modify the setup to avoid that address. The easiest solution is to move attack code 4 addresses forward in memory, so that the start address ends with 0x04 == no NULLs. Do that by moving one line of padding in new place.
	- return address within the app_main function 
4. Take a sample of application output when attack succeeds.

Return to repo as `attack_setup_notes.md`

## 4.2 Fix the vulnerability

Locate vulnerable code in `vulnerable.c` and fix it. Commit your project into repo.

