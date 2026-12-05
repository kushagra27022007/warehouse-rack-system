# warehouse-rack-system


A simple menu-driven C++ project that allocates pallets to warehouse racks using dynamic memory. Every object creation and destruction prints a trace message, so the full life cycle of memory is visible on screen.

Made as an Object Oriented Programming (C++) project, B.Tech CSE (Data Science), RTU.

## Objective

Use dynamic memory with destructors to manage warehouse racks.

## Features

- Create racks of different types (Small, Medium, Large)
- Each rack's pallet array is allocated dynamically with `new` and the size depends on the rack type
- Place a pallet in a rack
- Move a pallet from one rack to another
- Remove a pallet
- Remove a whole rack (all its pallets and memory are freed)
- Show rack-wise utilisation (used / capacity and percentage)
- Constructor and destructor trace messages for Pallet, Rack and Warehouse
- Exception thrown on rack overflow (and other errors like pallet not found)

## Rack Types

| Type   | Capacity (pallets) |
|--------|--------------------|
| Small  | 3                  |
| Medium | 5                  |
| Large  | 8                  |

## Classes

| Class       | Purpose |
|-------------|---------|
| `Pallet`    | Stores pallet id and weight. Prints a message when created and destroyed. |
| `Rack`      | Holds a dynamically allocated array of pallet pointers. Adds, takes out and displays pallets. Destructor frees all pallets and the array. |
| `Warehouse` | Holds an array of `Rack` objects and handles creating racks, placing, moving, removing and showing utilisation. |

## OOP Concepts Used

**Primary**
- Dynamic memory allocation (`new`, `delete`, `delete[]`)
- Destructors

**Supporting**
- Constructors
- Array of objects
- Classes and objects
- Exception handling (`try`, `throw`, `catch`)

## How to Run

Needs a C++ compiler such as g++.

```
g++ warehouse.cpp -o warehouse
./warehouse
```

On Windows:

```
g++ warehouse.cpp -o warehouse.exe
warehouse.exe
```

## Menu

```
1. Create rack
2. Place pallet in rack
3. Move pallet between racks
4. Remove pallet
5. Remove rack
6. Show rack utilisation
0. Exit
```

## Sample Output

```
Warehouse created

Enter choice: 1
Rack type (1-Small(3), 2-Medium(5), 3-Large(8)): 1
Rack 1 (Small) created, capacity = 3

Enter choice: 2
Rack no: 1
Pallet id: 101
Weight (kg): 10
Pallet 101 created
Pallet 101 placed in rack 1

Enter choice: 6
Rack 1 (Small) : 1/3 used, 33.3333%
   Pallets: 101

Enter choice: 5
Rack no: 1
Pallet 101 destroyed
Rack 1 destroyed
```

When a rack is full:

```
Error: Rack overflow! No space left in this rack
```

## Memory Handling

- `Rack` constructor: `pallets = new Pallet *[capacity];`
- Placing a pallet creates it with `new Pallet(...)`.
- Moving a pallet only shifts the pointer to the other rack, so nothing is copied or leaked.
- Removing a pallet deletes it.
- `Rack` destructor deletes every pallet still inside and then `delete[] pallets;`
- `Warehouse` destructor deletes all racks, so nothing is left in memory when the program exits.

## Author

Kushagra Basu
RTU Roll No: 25EACCS163
B.Tech CSE (Data Science), II Year - III Semester
