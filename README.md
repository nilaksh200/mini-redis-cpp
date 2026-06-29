<img src="https://cdn.prod.website-files.com/677c400686e724409a5a7409/6790ad949cf622dc8dcd9fe4_nextwork-logo-leather.svg" alt="NextWork" width="300" />

# In-Memory Key-Value Store in C++

**Project Link:** [View Project](https://nextwork.ai/projects/50d72fd7-7861-442e-b9a3-6e3dce89ee12)

**Author:** Nilaksh Pathak  
**Email:** nilaksh2004@gmail.com

---

![Image](https://nextwork.ai/exuberant_vermilion_joyful_penguin/uploads/50d72fd7-7861-442e-b9a3-6e3dce89ee12_hfhf9c7y)

## Building a Mini Redis from Scratch

### Project vision and goals

In this project, we are building a mini Redis clone in C++ that works as an in memory key value store. The application will use an LRU cache to store data efficiently and automatically remove the least recently used items when the cache reaches its capacity. We will also create a command parser to process commands like SET, GET, and DEL, and develop a TCP server using Winsock2 so clients can connect and interact with the cache over the network. As an additional challenge, we can support multiple clients at the same time using threads and mutexes for safe concurrent access.


## Setting Up the C++17 and Winsock2 Toolchain

### What this step achieves

In this step, I'm setting up... so that I can...

### Verifying Winsock2 initialization

When I ran the Winsock2 test program, it successfully initialized the Winsock2 library and displayed the message **"Winsock2 initialized successfully!"**. This confirmed that the networking library was installed correctly and could be used in the project.


![Image](https://nextwork.ai/exuberant_vermilion_joyful_penguin/uploads/50d72fd7-7861-442e-b9a3-6e3dce89ee12_8oomhwd0)

### Confirming the environment is ready

My setup was confirmed by successfully compiling and running a C++17 test program and a Winsock2 test program. The C++17 program compiled without errors, and the Winsock2 program displayed the message **"Winsock2 initialized successfully!"**, confirming that both the compiler and networking library were working correctly.


## Implementing the LRU Cache with O(1) Operations

### Design approach and data structures

In this step, I'm building... so that I can...

![Image](https://nextwork.ai/exuberant_vermilion_joyful_penguin/uploads/50d72fd7-7861-442e-b9a3-6e3dce89ee12_qo0ymm1p)

### How LRU eviction works in practice

When I try to GET a key that was evicted from the cache, it returns an empty value because the key no longer exists in the cache. In this test, the key "a" was evicted after adding "d", so GET a returns nothing, confirming that the eviction worked correctly.

## Designing the Command Protocol Parser

### Parsing SET, GET, and DEL commands

In this step I am building a command parser that allows the key value store to understand text commands instead of calling C plus plus methods directly. I am defining the command types and structure, creating a parser to convert user input into commands and arguments, and implementing an executor that runs those commands on the LRU cache and returns easy to read responses.


![Image](https://nextwork.ai/exuberant_vermilion_joyful_penguin/uploads/50d72fd7-7861-442e-b9a3-6e3dce89ee12_6wvbjwas)

## Launching the TCP Server and Serving Live Clients

### Winsock2 server architecture

In this step I am building a TCP server using Winsock2 so clients can connect to my key value store over the network. I am setting up the server to listen on port 7070, receive client commands, pass them to the command parser, and send back the correct responses. Then I will test the server by connecting with a client and running commands in real time.


### Cache eviction under real network load

When the cache is full and a new SET command arrives, the least recently used entry is automatically removed from the cache to make space for the new key value pair. This ensures the cache stays within its capacity limit.


## Handling Multiple Concurrent Clients with Threading

![Image](https://nextwork.ai/exuberant_vermilion_joyful_penguin/uploads/50d72fd7-7861-442e-b9a3-6e3dce89ee12_am9jhn4v)

### Mutex protection for thread-safe cache access

The mutex prevents multiple client threads from accessing or modifying the shared cache at the same time. This avoids race conditions and keeps the cache data consistent and free from corruption when several clients send commands simultaneously.


## Reflections and Takeaways

### Key tools and concepts mastered

I learned how to build an LRU cache with O1 performance using a hash map and a doubly linked list, how to parse text commands into structured operations, how to connect the logic to a TCP server using Winsock2, and how to make the server handle multiple clients safely with threads and a mutex.

### Time and challenges

It took me around a week to complete this project because I spent a significant amount of time learning the concepts, troubleshooting compilation and networking issues, and thoroughly testing each part before moving on.

I did this project today to learn how to build a networked key value store using C plus plus, implement an LRU cache, and create a TCP server. 

---

*Built with [NextWork](https://nextwork.ai) - [View this project](https://nextwork.ai/projects/50d72fd7-7861-442e-b9a3-6e3dce89ee12)*
