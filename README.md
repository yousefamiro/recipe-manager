# Recipe Manager

A C++ console program for managing recipes and meals. It was written as a university course project. Everything is held in memory while the program runs.

## Features

Admin:
- add, edit and delete recipes
- view all recipes and print a random one
- sort the meals into low, medium and high calories

User:
- view all recipes
- search recipes by name, by ingredients you have, by ingredients to avoid, or by difficulty
- save recipes to a favorites list

Three sample recipes and five sample meals are loaded when the program starts.

## Admin account

Username: admin
Password: admin123

You can also make your own account from Sign Up and pick the admin or user role.

## Build and run

```
g++ -o recipe_manager recipe_manager.cpp
./recipe_manager
```

Built with g++ and C++17.

Recipes and accounts are not saved to a file, so anything you add is gone when the program closes.
