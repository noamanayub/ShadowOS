## Shadow OS
Shadow OS is a custom 64 bit operating system built from scratch. It has a hybrid kernel secure folder sandboxing and an AI security agent that monitors system behavior. The goal of this project is to learn how boot kernel and OS work at a low level.

## What is Shadow OS
Shadow OS is a research operating system written in C and x86 64 assembly. It controls hardware directly without using Linux or Windows code. It includes memory management process scheduling drivers and security features like sandboxed folder access and an AI based security agent.
Real-world example:
This project is like building a mini Windows or Linux to understand how computers start run programs and protect files.

### Features
•	64 bit hybrid kernel architecture <br>
•	Secure folder level sandboxing for apps <br>
•	AI security agent to detect suspicious behavior <br>
•	Custom boot process using GRUB <br>
•	Memory management with paging <br>
•	Process scheduling and multitasking <br>
•	Keyboard mouse and framebuffer drivers <br>
•	Research focused security design <br>

### Technologies Used
•	x86 64 architecture <br>
•	GRUB2 bootloader <br>
•	Multiboot2 specification <br>
•	Paging and virtual memory <br>
•	Interrupts and system calls <br>
•	Virtual File System sandboxing <br>
•	Reinforcement learning based AI security logic <br>
•	GNU Make and Clang toolchain <br>

### Programming Languages Used
•	C for kernel core drivers and OS logic <br>
•	x86 64 Assembly for boot CPU setup and low level operations <br>
•	Makefile and shell scripts for build automation <br>

### How to Clone This Repository
Open a terminal and run this command:
```
git clone https://github.com/noamanayub/ShadowOS.git
```
Then go inside the folder:
```
cd ShadowOS
```
### Who Should Use This Project
•	Computer science students <br>
•	OS developers and kernel researchers <br>
•	Security researchers <br>
•	Anyone who wants to learn low level systems programming <br>

### Question and Answer Section
**Q1: Is Shadow OS a full replacement for Linux or Windows?** <br>
No. It is a research and learning operating system. <br>
**Q2: Why is sandboxed folder access important?** <br>
It prevents apps from reading system files and stealing data. <br>
**Q3: What does the AI security agent do?** <br>
It learns app behavior and blocks strange or dangerous actions. <br>
**Q4: Can I run this on real hardware?** <br>
Yes but it is mainly tested in QEMU or VirtualBox. <br>
**Q5: Why is this project valuable?** <br>
It proves deep knowledge of OS internals hardware control and security systems. <br>

## Developer Information
**Developed By:** Noaman Ayub <br>
**Complete Video Link:** [Youtube Link](https://youtu.be/EibWcOjVdfY) <br>
