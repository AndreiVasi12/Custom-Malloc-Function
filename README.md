# Custom Memory Allocator (malloc Implementation)

## Overview

This project is a custom implementation of the standard C memory allocation functions. It demonstrates how dynamic memory allocation works internally by managing memory blocks manually instead of relying on the operating system's default allocator.

The allocator maintains its own linked list of memory blocks, supports memory allocation and deallocation, reuses freed blocks when possible, and requests additional memory from the operating system when necessary.

The project was created as a learning exercise to better understand operating systems, memory management, pointers, and low-level programming concepts.

---
