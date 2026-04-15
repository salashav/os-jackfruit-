# Multi-Container Runtime Project

## Team Information
- Team Members: [Your Name & SRN], [Partner Name & SRN]

## Engineering Analysis
### 1. Isolation Mechanisms
We use PID, UTS, and Mount namespaces along with chroot to isolate containers.

### 2. Supervisor Lifecycle
Supervisor manages metadata and reaps children.

### 3. IPC and Synchronization
Pipes used for logging and CLI communication.

### 4. Memory Management
Soft and hard limits handled via kernel monitor.

### 5. Scheduling
Linux scheduler controlled via nice values.
