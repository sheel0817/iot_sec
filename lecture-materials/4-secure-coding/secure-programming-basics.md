
# Secure Programming Basics in C

## 1. Introduction to Secure Coding in IoT

Embedded and IoT devices often run on C/C++ firmware with limited memory and resources. This low-level control comes with a responsibility: coding securely to prevent vulnerabilities. Mistakes in C can lead to serious security issues, especially since C provides no automatic memory safety. Many security breaches in IoT devices stem from coding errors like memory mismanagement​. For example, a simple overflow of a buffer or a misused pointer can crash a device or allow an attacker to take control. In frameworks like **MITRE ATT&CK**, adversaries actively exploit such weaknesses to execute attacks (e.g. using a buffer overflow to run unauthorized code)​. Therefore, following secure programming principles is crucial. In this summary, we introduce key secure coding practices and common pitfalls (mapped to **Common Weakness Enumerations (CWEs)**) relevant to C in embedded systems. Even if you’re not yet comfortable with low-level concepts like the stack, heap, or pointers, we will explain the ideas in simple terms with examples.

## 2. Common Weaknesses in C Programming (and Why They Matter)

_CWE (Common Weakness Enumeration)_ is a community-maintained list of common software and hardware weaknesses​. Below, we discuss several high-impact CWEs in C programming that are especially relevant to IoT software. We’ll see how these weaknesses correspond to bad programming patterns, and show simple C code examples of **what _not_ to do** and how to do it better. Each weakness is tied to real attacks (as cataloged by MITRE ATT&CK) and has defensive measures (as in MITRE D3FEND and secure coding standards).

### 2.1 Buffer Overflow (CWE-120/121)

A **buffer overflow** occurs when a program writes more data into a buffer (an array or block of memory) than it can hold, which _overwrites adjacent memory locations_. In simple terms, think of a buffer as a container with a fixed size; writing past its end will spill into other data. This can corrupt variables, crash the program, or even let an attacker inject malicious code. In fact, buffer overflows often can be exploited to execute arbitrary code​

outside the program’s intended scope, making them extremely dangerous. They are one of the most common vulnerabilities in C-based software (classified under multiple CWE entries like CWE-121 for stack-based overflow).

**Bad Example (Buffer Overflow):**

```c
#include <stdio.h> 
#include <string.h>  
int main() {
  char name[10];
  printf("Enter your name: ");
  gets(name);  // BAD: gets() reads unbounded input, can overflow 'name'     
  printf("Hello, %s!\n", name);
  return 0;
}
```
In the above **bad code**, `name` is a buffer of 10 characters, but `gets()` will read any amount of input until a newline is found, **overflowing** the buffer if the input is too long. The program has no built-in check to stop a user (or attacker) from typing a very long name to overwrite memory. This could overwrite important data or return addresses on the stack, potentially allowing execution of injected code.

**Good Practice:** Always limit input to the buffer size and use safer functions. For example, use `fgets()` instead of `gets()` to specify the maximum characters to read. Also, functions like `strcpy` and `strcat` (which don’t check lengths) should be replaced with safer alternatives like `strncpy` and `strncat` (which take a max size)​.

**Safer Example (Preventing Overflow):**

```c
#include <stdio.h>
#include <string.h>
int main() {
  char name[10];
  printf("Enter your name: ");
  if (fgets(name, sizeof(name), stdin) != NULL) {  // reads at most 9 chars + '\0'
    // Remove newline if present
    name[strcspn(name, "\n")] = '\0';
    printf("Hello, %s!\n", name);
  }
  return 0;
}

```
Here, `fgets` ensures we never read more than 9 characters into `name` (leaving space for the `'\0'` terminator). We also trim the newline that `fgets` may store. This way, the buffer’s bounds are respected, preventing overflow. In general, to avoid buffer overflows, **always check that data fits** before copying it into a buffer. Security guidelines recommend practices such as: double-check buffer sizes, use safe library functions, and truncate or validate all inputs to reasonable lengths​. Many modern compilers even include protections (like stack canaries and fortify source) to detect or mitigate buffer overflows​, and frameworks like MITRE D3FEND catalog techniques like _Stack Frame Canary Validation (D3-SFCV)_ to detect stack smashing​. However, the first line of defense is writing code that _never overflows a buffer in the first place_.

_Real-world relevance:_ Buffer overflows are not just theoretical. For instance, an overflow in Apple’s AirDrop interface (iOS 13.4) allowed attackers to gain root access to a device with no user interaction​. This is exactly the kind of vulnerability that MITRE ATT&CK techniques highlight. By coding defensively to prevent overflows, we remove a big class of bugs that attackers would otherwise exploit.

### 2.2 Use-After-Free (CWE-416)

A **use-after-free** bug happens when a program continues to use memory _after_ it has been freed (returned to the system). In C, when you allocate memory on the heap (using functions like `malloc`), you eventually free it with `free()` when you’re done. But if your code mistakenly uses the pointer after freeing, you now have a pointer referencing memory that is no longer valid (often called a _dangling pointer_). The CWE definition puts it simply: the program “references memory after it has been freed”​. This can lead to unpredictable behavior – the freed memory might be reallocated for another purpose, so reading or writing to it could corrupt other data or crash the program. Attackers can sometimes exploit use-after-free bugs to execute code or escalate privileges, especially in complex software like web browsers.

**Bad Example (Use-After-Free):**

```c
#include <stdio.h>
#include <stdlib.h>
int main() {
  int *data = malloc(sizeof(int) * 1);
  *data = 42;
  free(data);     // BUG: data is freed, but we still attempt to use it     
  printf("Value: %d\n", *data);  // Use-after-free: 'data' is invalid now
  return 0;
}
```
In this bad example, we allocate an integer, free it, and then _still use the pointer_. After `free(data)`, the pointer `data` is dangling – it points to memory that might now be reused for something else. The `printf` might print `42` (if nothing else reused that memory yet), or garbage, or cause a crash. In a malicious scenario, an attacker could allocate something in that freed space and manipulate the program’s behavior.

**Good Practice:** Never use memory after freeing it. If you free a pointer and it’s possible your code might still refer to it later, a common defensive practice is to set the pointer to NULL immediately after freeing. This is called _pointer nullification_ (and is actually noted in MITRE D3FEND as **Reference Nullification** technique D3-RN)​. A NULL pointer is easy to check and will cause a crash if mistakenly used, alerting you to the bug (better than silently corrupting data). Always ensure that any attempt to use a pointer is preceded by a check that it’s not NULL and that you _still own that memory_. In the above example, the fix could simply be to move the `printf` _before_ the `free(data)`, or not free the data until after using it. If a pointer must be freed earlier, avoid accessing it again.

**Safer Example (Avoiding Use-After-Free):**

```c
int *data = malloc(sizeof(int)); 
if (!data) {
	/* handle allocation error */ 
}
*data = 42; 
free(data);
data = NULL;  // prevent dangling pointer // 
... later code ... 
if (data != NULL) {
  printf("Value: %d\n", *data);
}
```

Here we freed `data` and set it to NULL. Later, we check `if (data != NULL)` before using, so we won’t wrongly access freed memory. The key is discipline in memory management: pair every `malloc` with a `free` when appropriate, and never use memory after freeing it. Tools like Valgrind can help catch use-after-free errors in testing. Following secure coding standards (like CERT C guidelines) also helps; for example, CERT C has rules to **avoid dangling references**. In fact, CERT C++ specifically recommends setting pointers to null after deletion​. These practices align with defensive measures in frameworks like MITRE D3FEND (e.g., _Null Pointer Checking_ and _Reference Nullification_ are techniques to counter such issues​).

### 2.3 Uninitialized Memory (CWE-457)

An **uninitialized variable** is a variable that has been declared but not given a definite value before it’s used. In many languages, variables get default values (e.g., 0 or null), but in C, **local (stack) variables are not initialized by default**​. They will contain whatever random bits were already in that memory location (often called "junk" or "garbage" data). Using an uninitialized variable leads to _unpredictable or unintended results_ 
because you’re basically reading whatever was left in memory. At best, this causes incorrect behavior; at worst, it could leak sensitive data or influence program flow in a security-critical way.

**Bad Example (Uninitialized Variable):**

```c
#include <stdio.h>
int main() {
  int temperature;  // uninitialized local variable
  if (temperature > 30) {
    printf("It's hot!\n");
  } else {
    printf("It's cool.\n");
  }
  return 0;
}

```

Here `temperature` is never set, but the code checks `if (temperature > 30)`. This condition is meaningless because `temperature` contains an arbitrary value. The program might print "It's hot!" or "It's cool." arbitrarily depending on whatever junk data happened to be in that stack location. This kind of bug can also masquerade as other issues; for example, if `temperature` accidentally starts at 42 (just by chance), the program will always think it’s hot, which is confusing behavior.

From a security perspective, uninitialized memory could inadvertently expose data. For instance, if that memory slot was used previously to store a secret or a pointer, and now you print it or send it over a network without initializing it, you might leak that secret. Attackers might also craft inputs that take advantage of uninitialized-state logic bugs.

**Good Practice:** Always initialize your variables before use. This can be as simple as setting `int temperature = 0;` when you declare it. For arrays or structs, you can use functions like `memset` to zero them out, or use `calloc` instead of `malloc` to allocate cleared (zero-filled) memory. By initializing, you define a known starting state. Many secure coding standards (CERT, MISRA C, etc.) have rules requiring initialization of variables. MITRE D3FEND also lists **Variable Initialization** as a defensive technique for good reason – it prevents unpredictable behavior from stray memory values. Modern compilers will often warn you if it detects a code path that uses a variable without setting it (heed those warnings!).

**Safer Example (Initialized Variable):**

```c
int temperature = 0;  // initialized to a safe default 
if (temperature > 30) {
  printf("It's hot!\n");
 } else {
  printf("It's cool.\n");
}
```

This code will always print "It's cool." because we explicitly set `temperature` to 0. In a real program, you’d probably get a value from a sensor or input before using it. The important part is that until it’s set, we don’t use it. By consistently initializing variables, we eliminate CWE-457 issues and make the code’s behavior deterministic.

### 2.4 Missing Bounds Checking (Out-of-Bounds Access)

**Lack of bounds checking** refers to code that fails to verify that an index or pointer is within the valid range before using it. This is a broader way of looking at buffer issues. Buffer overflows (writing past an array’s end) are one result of missing bounds checks. Another result is an **out-of-bounds read** (CWE-125) – when code reads data beyond the buffer’s limits. Out-of-bounds reads won’t modify memory, but they can cause crashes or leak data. Essentially, any time you access an array element or pointer, you need to ensure the index or address is within the intended bounds.

For example, if you have an array of length 5, valid indices are 0–4. Accessing index 5 or -1 would be out of bounds. Unlike some languages that would throw an error, C will not stop you – it will happily access memory at that invalid index, leading to undefined behavior. This is why **manual bounds checking** is critical in C.

**Bad Example (No Bounds Check on Array Index):**

```c
#include <stdio.h>
int main() {
  int numbers[5] = {10, 20, 30, 40, 50};
  int index;
  printf("Enter an array index: ");     
  scanf("%d", &index);     // No check if index is in [0,4]     
  printf("Value: %d\n", numbers[index]);  // danger if index < 0 or > 4
  return 0;
}
```


If the user enters `7` or `999` or `-3`, the program will attempt to read `numbers[index]` outside the array. This could print some nonsense value or cause a segmentation fault. In an embedded system, reading or writing out of bounds might corrupt memory-mapped hardware registers or other critical data, possibly leading to a system crash or malfunction. An **out-of-bounds read** (like reading `numbers[7]`) might fetch whatever happens to be in that memory location (could be another variable or unused memory). In some cases, attackers can leverage out-of-bounds reads to obtain sensitive info (for example, the infamous Heartbleed bug in OpenSSL was an out-of-bounds read that leaked private data). Out-of-bounds writes are essentially buffer overflows which we already discussed.

**Good Practice:** Always perform bounds checking on indices and pointers. When reading user input that will be used as an array index or length, validate that it’s within the allowed range _before_ using it. When iterating over arrays, make sure your loop limits are correct (a common bug is off-by-one errors that go one past the end). If you’re copying data, verify the destination has enough space for what you intend to copy. As a rule: **never trust an index or length value until you’ve checked it**.

**Safer Example (With Bounds Checking):**

```c
int numbers[5] = {10, 20, 30, 40, 50}; 
int index; 
printf("Enter an array index (0-4): "); 
if (scanf("%d", &index) == 1) {
  if (index >= 0 && index < 5) {
    printf("Value: %d\n", numbers[index]);
  } else {
    printf("Index out of range!\n");     
  }
}
```

Now the code checks `index` is within 0 to 4 before accessing the array. If not, it prints an error instead of doing an invalid access. This simple check prevents both buffer overrun and underrun. It’s a form of **input validation** specifically for array bounds, which leads us to the next point.

### 2.5 Improper Input Validation

**Input validation** means verifying any input to the program (from users, sensors, network, etc.) meets the expected format and range _before_ using it. Insecure programs often **“trust” inputs too much**, which can lead to a variety of problems: buffer overflows (too much data where a smaller amount was expected), injection of malicious data, or logical errors. In an embedded/IoT context, inputs might be commands from a mobile app, data from a network socket, sensor readings, or even values stored in flash. All of these should be treated skeptically until validated.

Improper input validation is a broad issue, but some examples include: not checking that a string fits in a buffer (leading to overflow), not validating that a numeric value is within a safe range (leading to arithmetic issues or out-of-bounds access), or not sanitizing input that will be used in a command or SQL query (leading to injection attacks). It is often said that **input validation is the first line of defense** against attacks​. If you ensure inputs are proper, many attacks can be stopped early.

**Bad Example (No Input Validation):**

Imagine a simple command parser on an IoT device that receives commands over serial or network:

```c
char cmd[4];
printf("Enter command (yes/no): ");
scanf("%3s", cmd);  // limit length to 3 to avoid overflow, but... 
if (strcmp(cmd, "yes") == 0) {
  perform_action(); 
} else if (strcmp(cmd, "no") == 0) {
  cancel_action();
} else {
  printf("Unknown command!\n"); 
}
```


Here we at least prevented overflow by using `%3s` in `scanf` (good), but we **did not validate the input content beyond length**. If a user types "YES" (uppercase), our program will say "Unknown command!" because we only accept lowercase "yes". This might be fine, but consider if an attacker tries inputs like "ye" or "yesssss" or even non-printable characters. Those might not overflow the buffer, but could the logic handle it? Perhaps not. In this trivial example, the consequence is minor (unrecognized command), but in other cases, poor validation could lead to much worse (e.g., a string containing format specifiers like "%s" in certain `printf` calls could cause a format-string vulnerability if not handled).

A more dangerous scenario: not validating numerical input. Suppose we have a function that takes a length from input:

```c
printf("How many bytes to read? ");
int n;
scanf("%d", &n);
char buffer[100];
read_bytes(buffer, n); // reads n bytes into buffer`
```

If the user (or attacker) inputs 500, our code will attempt to read 500 bytes into a 100-byte buffer – a classic overflow – because we never checked that `n <= 100`. This ties input validation directly to memory safety.

**Good Practice:** For every input, think about what constitutes “valid” data. Check size, length, format, and range. If you expect a yes/no string, perhaps accept variations (to be user-friendly), but more importantly, reject anything unexpected. If you expect a number 0–100, enforce that. If input should be only alphanumeric characters, ensure no disallowed characters are present. This is often called **whitelisting** (accept only known-good patterns) vs just blacklisting bad characters. Also, handle error cases (e.g., what if `scanf` fails or returns a huge number). In C, functions like `strtol` can help detect if a string is a valid number and within range. For strings, you might limit length and also sanitize or escape characters if they will be used in contexts like file names or commands.

Proper input validation thwarts many attacks. It can prevent obvious issues like overflow (as in the length example) and less obvious ones like code injection. In web contexts, lack of input validation leads to SQL injection, XSS, etc., but even in embedded, similar principles apply (e.g., command injection in device interfaces). As a security note, **never trust input data**: treat it as malicious until proven otherwise. This mindset helps you remember to validate always.

# 3. Secure Coding Best Practices and Defensive Techniques

Having looked at common pitfalls, here is a summary of best practices to write secure and robust C code for embedded systems:

- **Use Safer Functions and Libraries:** Prefer functions that enforce limits. For example, use `snprintf` instead of `sprintf`, `fgets` instead of `gets`, and bounded string functions (`strncpy`, `strncat`) instead of their unsafe counterparts​. Consider using well-tested libraries or frameworks that provide safer abstractions. For instance, the Safe C String Library or Microsoft’s `strsafe.h` provide functions that help avoid buffer issues​. Keep in mind, even “safer” C functions require using them correctly (e.g., `strncpy` won’t null-terminate if the source fits exactly, so you must handle that).
    
- **Memory Management Discipline:** Always free allocated memory when no longer needed to avoid leaks, but **free exactly once** to avoid double-free errors. After freeing, invalidate pointers (set to NULL) so you don’t accidentally use them​. Check pointer validity (non-NULL, within expected range) before dereferencing. Essentially, manage the heap with care – every `malloc`/`calloc` should eventually have a corresponding `free` in a well-designed program.
    
- **Bounds Checking and Validation:** As emphasized, never assume an array access or copy will fit – explicitly check your indices, lengths, and counts. When reading inputs or processing data, validate everything. This includes checking string lengths, array indices, loop bounds, and function return values. For example, if you read from a sensor into a buffer, ensure you don’t read more bytes than the buffer can hold. If you use an index from input, validate it. If a function returns an error or a size, check it before proceeding. These defensive checks make the code more robust and prevent many CWEs.
    
- **Initialize Variables:** Don’t leave variables, especially critical ones, in an indeterminate state. Initializing loop counters, pointers, and buffers (e.g., using `memset` to zero out a struct) can prevent bugs from uninitialized data. It also makes the code easier to reason about since you know the starting state of every variable.
    
- **Validate Inputs (All Inputs Everywhere):** Treat input from _any_ external source as untrusted. This includes user input, network data, sensor readings, inter-process messages, etc. Implement both **syntactic validation** (correct format, length, type) and **semantic validation** (make sure values make sense in context)​. For example, if a field should be an IP address, first ensure it only contains digits and dots in the right pattern (syntactic), then ensure each octet is 0–255 (semantic). Robust input validation is your first line of defense against injection attacks and unexpected behavior​.
    
- **Error Handling and Fail-Safe Defaults:** Check the return values of functions and system calls. In embedded C, functions like `malloc` can fail (return NULL) if memory is low; if you don’t check, you might dereference a NULL pointer (crash) or, worse, assume something exists when it doesn’t. If an error occurs, handle it gracefully – maybe retry, reset, or at least safely terminate the operation. Use fail-safe defaults – if input is bad or a subsystem fails, the code should err on the side of safety (e.g., reject a command or shut down in a safe way) rather than proceeding with bad data.
    
- **Follow Secure Coding Standards:** Leverage existing standards and guidelines that capture decades of wisdom. For C in embedded systems, **CERT C** and **MISRA C** are widely used standards that include rules to avoid exactly the issues we discussed. These standards cover everything from buffer overflows and pointer misuse to integer overflow and concurrency issues. Adhering to such standards improves security and reliability​. Many static analysis tools (like Coverity, Cppcheck, Splint, or commercial ones like Klocwork) can check your code against these rules and detect potential vulnerabilities early. In fact, incorporating static analysis into your development can catch buffer overflows, memory leaks, etc., as you code​. This is a proactive way to eliminate flaws before they cause problems.
    
- **Use Defensive Techniques and Modern Features:** Where possible, use compiler and OS security features. Enable stack protections (`-fstack-protector`, `/GS` on MSVC), use address sanitizer in testing, etc. These don’t replace good coding but provide safety nets. Modern IoT platforms might offer hardened C libraries or memory protection units (MPUs) – utilize them. The MITRE D3FEND matrix includes many of these defensive techniques (like _Pointer Authentication, ASLR, canaries_), which map to making exploits harder​. While as a student you might not implement these hardware/OS features yourself, be aware they exist. For instance, if your microcontroller has an MPU, configuring it to guard memory regions can turn some buffer overflows into mere crashes rather than exploitable conditions.
    
- **Keep Security in Mind Throughout Development:** Secure coding isn’t a one-time task, it’s a mindset. During design, think about how someone might misuse your function or what happens if it gets unexpected data. During implementation, consistently apply the principles above. During testing, include negative tests (feed in bad data, too much data, wrong data types) to ensure the software safely handles them (e.g., does it reject and log an error, or does it crash?). Practices like code review are also invaluable – another pair of eyes might spot a risky piece of code you overlooked. Over time, these habits will drastically reduce the introduction of vulnerabilities.
    
## 4. Conclusion

Secure programming for embedded IoT systems requires care, but it’s achievable by understanding and avoiding common pitfalls. We’ve seen how bugs like buffer overflows, use-after-free, and uninitialized variables in C can lead to serious vulnerabilities, and how they are classified (CWEs) and exploited (per MITRE ATT&CK). The key takeaway is that **defensive coding practices make a huge difference** in software security and resilience. By using safer functions, validating all inputs, managing memory diligently, and following established coding standards, you can preempt many attacks. Remember that in IoT, the cost of a security flaw is high – it could mean a safety issue or a device takeover. So, start building good habits now: never trust inputs, keep an eye on your buffers and pointers, and think like an attacker when you test. Adopting these secure coding principles will help you write C code for embedded systems that is not only robust and reliable but also resistant to the common weaknesses that attackers target. In short, write C code as if someone’s trying to break it – because someday, someone will try. With the practices outlined here, you’ll make their job significantly harder and keep your IoT devices safer in the process.

## 5. Assignment: Spot the Vulnerabilities in a C Program

**Instructions:**  
Review the code homework.c in the repo. It simulates a user editing a profile on an IoT device. It contains **multiple security flaws**.  
For each flaw you find, fill in a table line at the return file `homework_vulnerabilites.md` with:
- **Line number**
- **What is wrong**
- Which **CWE ID** it matches


