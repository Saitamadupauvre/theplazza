
#  Plazza

Multi-threading pizzeria simulation written in C++.

> This is a school project completed as part of my Bachelor's coursework in Computer Science at Epitech.

## About

Plazza simulates a pizzeria's kitchen: orders come in, are queued (`SafeQueue`), and dispatched to a pool of cook threads (`ThreadPool`) running in separate kitchen processes, synchronized with mutexes and condition variables (`Mutex`, `ConditionVariable`, `ScopedLock`) and communicating over a custom packet protocol (`Packet`, `PacketIO`).

## What I did

Group project (3 people). I worked on the concurrency primitives and process/thread orchestration layer alongside my teammates, who focused on the order/kitchen simulation logic and networking.

## Skills

- Multi-threading and inter-process communication in C++ (threads, processes, shared queues)
- Concurrency primitives from scratch (mutex, condition variable, scoped lock wrappers)
- Producer/consumer architecture with a thread pool
- Custom binary protocol design and serialization
- CI pipeline setup (GitHub Actions) and CMake builds

## Team Members

  
  

| Contributor | GitHub Profile |
|  :---  |  :---  |
|  **Alban Lembrez**  |  [@AlbanLembrez](https://github.com/Saitamadupauvre)  |
|  **Frederick Jeffcock**  |  [@FrederickJeffcock](https://github.com/Quinceyyyy)  |
|  **Maeva Arroniz**  |  [@MaevaArroniz](https://github.com/Maeva2630)  |


## Getting Started

  
  

###  Clone

  

```bash

git  clone  git@github.com:EpitechPGE2-2025/G-CCP-400-MPL-4-1-theplazza-1.git

cd  G-CCP-400-MPL-4-1-theplazza-1

```

  

###  Build

  

To compile the source code into a `plazza` bin, execute:

```bash

make

```

You will see a `plazza`bin at the root of your directory.

  

###  Usage

  

####  Step 1: Launch the program

```bash

./plazza  X  Y  Z

```

args:

- X: Multiplier to the time the pizza take to "cook".

- Y: Cooks per kitchen.

- Z: amount of time in between refreshing the ingredients stock.

  

####  Step 2: Order your pizzas

  

```bash

./plazza  2  5  2000


PIZZA  SIZE  AMOUNT

```

args:

- PIZZA: type of pizzas [ regina; margerita; fantasia; americana ].

- SIZE: size of the pizza [ S; M; L; XL; XXL ].

- AMOUNT: amount of pizzas to cook.