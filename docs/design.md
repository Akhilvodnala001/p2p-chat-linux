## Design Decisions

### Why TCP?
TCP provides reliable, ordered, and congestion-controlled communication, making it ideal for chat-style IPC.

### Why select()?
select() allows monitoring multiple file descriptors (stdin + socket) without multithreading, simplifying synchronization and improving determinism.

### Message Framing
A custom protocol header is implemented to handle TCP stream behavior and prevent message boundary issues.

### Error Handling
All socket operations check return values to handle peer crashes, network failures, and partial transmissions.

