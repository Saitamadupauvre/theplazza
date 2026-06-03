
#  Plazza

  

Multi-threading written in C++.

  

## Team Members

  
  

| Contributor | GitHub Profile |

|  :---  |  :---  |

|  **Alban Lembrez**  |  [@AlbanLembrez](https://github.com/Saitamadupauvre)  |

|  **Frederick Jeffcock**  |  [@FrederickJeffcock](https://github.com/Quinceyyyy)  |

|  **Maeva Arroniz**  |  [@MaevaArroniz](https://github.com/https://github.com/Maeva2630)  |

  

<a  href="https://github.com/EpitechPGE2-2025/G-ING-401-MPL-4-1-cartridge-1/graphs/contributors">  <img  src="https://contrib.rocks/image?repo=EpitechPGE2-2025/G-ING-401-MPL-4-1-cartridge-1"  alt="Contributors Diagram"  />  </a>

  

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