# Peer-to-Peer Chat System using TCP (Linux)

## Overview
This project implements a two-process, cross-system IPC mechanism using TCP sockets on Linux. The system enables full-duplex communication between a server and a client using event-driven I/O.

## Features
- Cross-machine communication
- Full-duplex messaging
- Custom application-layer protocol
- select()-based I/O multiplexing
- Graceful disconnection handling

## Build
make

## Run
Server:
./server

Client:
./client <server_ip>

## Technologies
- POSIX sockets
- TCP/IP
- select()
- getaddrinfo()
- Linux system programming

