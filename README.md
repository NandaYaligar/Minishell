# Minishell
Aim:
To design and implement a mini shell that mimics the basic functionality of the BASH shell using Linux kernel system calls and inter-process communication mechanisms.

Description:

* Developed a custom command-line shell capable of executing user commands by interacting directly with the Linux kernel.
* Implemented process creation and management using system calls such as fork(), exec(), and wait().
* Handled inter-process communication through signal handling, enabling the shell to respond correctly to user-generated signals.
* Implemented special keyboard interrupt handling (e.g., Ctrl + C) to terminate running processes without exiting the shell.
* Designed efficient string parsing and tokenization logic to interpret user commands and arguments.
* Structured the shell in a modular way to allow future extensions such as command history, job control, and built-in commands.

Technologies Used:
* Linux Kernel System Calls
* IPC – Signal Handling
* Process Management
* String Pointers and Command Parsing in C
