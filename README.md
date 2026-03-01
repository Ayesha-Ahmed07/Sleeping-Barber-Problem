# Sleeping Barber Problem

## Table of Contents

- Motivation
- Features
- Installation
- How It Works
- OS Concepts Covered

## Motivation

This project implements the classic Sleeping Barber Problem using Operating System concepts like threads, semaphores, and mutexes. 
It's designed to simulate real-world concurrency challenges in a barbershop setting, demonstrating synchronization, resource sharing, and multithreaded service handling in C.

## Features

- Simulates a real-world barbershop using multithreading
- Implements semaphores and mutex locks for proper synchronization
- Includes a "Lucky Customer" feature with a 40% discount
- Generates detailed billing and feedback reports for each customer
- Tracks and restocks product inventory automatically when low
- Demonstrates robust file I/O operations for persistent logs
- Supports up to 6 concurrent customers

## Installation

Prerequisites:
- GCC compiler installed on a Linux System or Windows

Steps:
 - Save the source code as: sleeping_barber.c
 - Open a terminal and run:

```
gcc sleeping_barber.c -o barber -lpthread
```
 - Run the program:
```
./barber
```
- Make sure these files are in the same directory:
billing.txt - auto-generated
inventory.txt
Os_concept.txt - for displaying OS concepts
feedbackFile.txt - auto-generated

## How It Works

- Customers arrive and wait in the barbershop if seats are available (max 6).
- If the barber is asleep, customers wake him up.
- A lucky customer is chosen to get a 40% discount.
- Each customer receives a random service (Haircut, Shave, Facial, or Full Service).
- Services are simulated using delays (sleep/usleep).

After service:
- A bill is generated
- Feedback is logged
- The customer leaves the shop

At closing time:
- Product inventory is checked
- Low-stock items are automatically restocked

## OS Concepts Demonstrated

- Threads & Multithreading: Multiple customer threads and a dedicated barber thread

- Semaphores: Control access to waiting room, chair, and service flow

- Mutex Locks: Synchronize shared queue and data

- File I/O: Logs for billing, feedback, and inventory

- Concurrency & Synchronization: Classic producer-consumer-like scenario

- Simulated Real-Time Events using sleep, usleep, and random delays
