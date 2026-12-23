# Recipe Manager

Recipe Manager is a C++ console program for keeping recipes and meals. It has accounts with two roles: an admin who manages the recipe collection, and a user who browses it, searches it and keeps a list of favorites. Everything is held in memory while the program runs; nothing is written to a file.

The program is one source file, `recipe_manager.cpp`, 658 lines, built with g++ and C++17. It uses `struct` and plain functions, with global arrays holding the accounts, the recipes and the meals.

## How the data is held

Three structures and three global arrays carry all the state.

`struct User` holds `username`, `password`, `role` (the text `admin` or `user`), `favoriteCount` which starts at 0, and `favoriteRecipeIDs[100]`, the recipe ids this user has saved.

`struct Recipe` holds `id`, `name`, `ingredients[10]`, `ingredientCount`, `instructions`, `cookingTime` in minutes, and `difficultyLevel` (the text `Easy`, `Medium` or `Hard`).

`struct Meal` holds `name`, `ingredients` as a single string, and `calories`.

The arrays are `User users[100]` with `userCount`, `Recipe recipes[100]` with `recipeCount`, and `Meal meals[100]` with `mealCount`. Each count is the number of slots in use, and every function that adds an item writes at the current count and then increments it.

## The start screen

`main()` loads the sample data first: `addSampleRecipes()` fills three recipes and `addSampleMeals()` fills five meals. It then creates one admin account and prints a banner:

```
====================================
   Welcome to Recipe Manager System
====================================
Sample recipes and admin account loaded:
Username: admin
Password: admin123
```

That account is `admin` / `admin123` with the role `admin`. It is added with an aggregate initializer, so `favoriteCount` is 0 and the favorites array is left uninitialised, which is harmless because nothing reads it while the count is 0.

## Main menu

The main menu prints three choices and loops until Exit:

```
Main Menu:
1. Sign Up
2. Login
3. Exit
Choose an option:
```

The choice is read with `getline` into a string, parsed with `stringstream`, and checked to be between 1 and 3; anything else prints `Invalid choice. Please enter 1-3:` and asks again. Option 1 calls `signUp()`, option 2 calls `login()` and then opens the admin menu or the user menu depending on the role, and option 3 prints `Thank you for using Recipe Manager. Goodbye!` and ends the program.

## Sign Up

Asks for a username, a password, and a role. The username and password are read with `cin >>`, so they cannot contain spaces. The role is read in a loop until it is exactly `admin` or `user`; anything else prints `Invalid role. Please enter 'admin' or 'user'.` The new account is appended to the users array and the screen shows `Account created successfully!`.

There is no check that the username is already taken, and no check that the users array still has room.

## Login

Asks for a username and a password and compares them against every account in the array. If both match, it prints `Login successful! Welcome, <username>!` and opens the admin menu for the `admin` role or the user menu for the `user` role. If nothing matches it prints `Invalid username or password.` and returns to the main menu.

## Admin menu

Seven options, looped until Logout:

```
Admin Menu:
1. Add Recipe
2. View All Recipes
3. Generate Random Recipe
4. Edit Recipe
5. Delete Recipe
6. Categorize Meals by Calories
7. Logout
Enter choice:
```

The choice is validated the same way as the main menu, between 1 and 7. Each option calls its function and the menu comes back, except option 7 which prints `You have been logged out.` and returns to the main menu.

### Add Recipe (admin option 1)

Builds a new recipe field by field. The id is set to `recipeCount + 1`. It then reads, in order: the name with `getline`; the number of ingredients, retried until it parses as a number between 1 and 10; one `getline` per ingredient; the instructions as one line; the cooking time, retried until it parses as a number greater than 0; and the difficulty, retried until it is exactly `Easy`, `Medium` or `Hard`. The finished recipe is stored and the screen shows `Recipe added successfully!`.

Before reading the name it calls `cin.ignore()` once. Because the menus read with `getline`, the input stream is already clean at that point, so the ignore eats the first character of the name you type. Typing `TestDish` stores `estDish`.

### View All Recipes (admin option 2, user option 1)

Prints `====== Available Recipes (n) ======` with the count, then every recipe with its position in brackets, calling the shared display function for each one. If there are no recipes it prints `No recipes found.`

Each recipe is printed as id, name, ingredients separated by commas, cooking time in minutes, difficulty, the instructions, and a line of dashes.

### Generate Random Recipe (admin option 3)

Reseeds the random generator with the current time, picks `rand() % recipeCount`, and prints that recipe through the display function, with the line `Here's a random recipe for you to try:` above it. If there are no recipes it prints `No recipes available.`

Because it reseeds on every call, two calls inside the same second pick the same recipe.

### Edit Recipe (admin option 4)

Asks for a recipe id, retried until it parses as a number, then searches for that id. If it finds it, it asks for every field again and shows the old value in brackets, for example `New Recipe Name (Green Salad):`. The number of ingredients, the cooking time and the difficulty go through the same validation loops as Add Recipe. When it finishes it prints `Recipe updated successfully!` and stops after the first matching recipe. If no recipe has that id it prints `Recipe not found.`

Every field is written from a fresh `getline`, so pressing Enter without typing anything replaces that field with an empty string rather than keeping the old value.

### Delete Recipe (admin option 5)

Asks for an id, finds it, then shifts every later recipe one slot to the left and decreases `recipeCount`, which removes it. It prints `Recipe deleted successfully!`, or `Recipe not found.` if the id does not exist. There is no confirmation prompt before deleting.

### Categorize Meals by Calories (admin option 6)

Sorts the meals into three buckets by calories: under 300, 300 to 500, and over 500. It uses three local arrays of 100 meals each and three counters, then prints three sections headed `Low Calorie Meals (<300)`, `Medium Calorie Meals (300-500)` and `High Calorie Meals (>500)`, each meal shown as name, ingredients and calories. A section prints its heading even when it has no meals in it.

The five sample meals come out as: Fruit Smoothie and Vegetable Soup in low, Chicken Salad in medium, Beef Burger and Pasta Carbonara in high.

## User menu

Five options, looped until Logout:

```
User Menu:
1. View All Recipes
2. Search Recipes
3. Add Recipe to Favorites
4. View Favorite Recipes
5. Logout
Enter choice:
```

Option 1 is the same list as the admin view. Option 5 prints the logout line and returns to the main menu.

### Search Recipes (user option 2)

Prints a submenu and asks for a number between 1 and 4:

```
Search Recipes by:
1. Name
2. Available Ingredients
3. Excluded Ingredients
4. Difficulty Level
```

1. Name: reads a name with `getline` and prints every recipe whose name contains that text, using `string::find`. The match is a substring and it is case sensitive.
2. Available Ingredients: reads how many ingredients you have (1 to 10) and then each one, then prints every recipe whose full ingredient list is covered by what you listed. The comparison is exact string equality, so `tomato` does not match `2 tomatoes`.
3. Excluded Ingredients: reads how many ingredients to avoid and their names, then prints every recipe that contains none of them.
4. Difficulty Level: reads `Easy`, `Medium` or `Hard` in a loop until one of those is typed, then prints every recipe at that level.

If nothing matched, it prints `No matching recipes found.` A recipe that matches is printed in full, the same way as the list view.

### Add Recipe to Favorites (user option 3)

Asks for a recipe id, checks that a recipe with that id exists, and stores the id in the logged-in user's favorites array at the current count. It prints `Recipe added to favorites!`, or `Recipe not found.` if there is no such recipe. It does not check whether the recipe is already in the list, and it does not check the 100-entry limit.

### View Favorite Recipes (user option 4)

If the user has no favorites it prints `No favorite recipes yet.` Otherwise it walks the saved ids and, for each one, searches the recipe array for a matching id and prints that recipe. An id with no matching recipe is skipped silently, which is what happens if the recipe was deleted after being saved.

## The functions

### `void addSampleRecipes()`

Takes nothing and returns nothing. Fills the first three slots of `recipes` with three hard-coded recipes, Pasta with Tomato Sauce, Green Salad and Grilled Chicken, each written as an aggregate initializer with its ingredients, instructions, cooking time and difficulty. It increments `recipeCount` after each one. It is called once at the top of `main()` so the program has something to show before anyone adds anything.

### `void addSampleMeals()`

Takes nothing and returns nothing. Adds five meals, Chicken Salad, Beef Burger, Fruit Smoothie, Vegetable Soup and Pasta Carbonara, with their ingredient strings and calorie counts, incrementing `mealCount`. Called once at the top of `main()`. These five are the only meals the program ever has, because there is no function that adds a meal.

### `void displayRecipe(const Recipe& r)`

Takes one recipe by const reference, so it is not copied and not modified. Prints it in the standard block: `ID`, `Name`, `Ingredients` joined with `, `, `Time` in minutes, `Difficulty`, `Instructions`, then a line of 40 dashes. Returns nothing.

It is the single place that formats a recipe, and it is used by `displayRecipes`, `printRandomRecipe`, `searchRecipes` and `viewFavorites`.

### `void displayRecipes()`

Takes nothing and returns nothing. If `recipeCount` is 0 it prints `No recipes found.` and returns early. Otherwise it prints the header with the count and loops over the array, printing the position in brackets and calling `displayRecipe` for each one. Called by admin option 2 and user option 1.

### `void categorizeMealsByCalories()`

Takes nothing and returns nothing. Declares `Meal low[100]`, `medium[100]`, `high[100]` and three counters, then loops over `meals` and copies each meal into the bucket its calories fall in: below 300, 300 to 500 inclusive, or above 500. It then prints the three sections, each meal as name, ingredients and calories followed by a dash line. Called only by admin option 6. The buckets are local, so the sorting is not kept anywhere after the function returns.

### `void logout()`

Takes nothing and returns nothing. Prints `You have been logged out.` The menu functions return to the main menu on their own because their loop condition is the logout choice, so this function does no other work.

### `bool signUp()`

Takes nothing. Creates a local `User newUser`, reads `username` and `password` with `cin >>`, then loops reading `role` until it is exactly `admin` or `user`, printing `Invalid role. Please enter 'admin' or 'user'.` otherwise. It stores the account at `users[userCount++]` and prints `Account created successfully!`.

It returns `true` always, and `main` ignores the return value. It does not check for a duplicate username or a full array.

### `int login(string& role)`

Takes a `string` by reference, which is where the role of the account that matched gets copied. Reads a username and a password with `cin >>`, then loops over every account looking for an exact match on both.

Returns the index of the matching account in `users`, or `-1` if nothing matched. On a match it also writes the account's role into the `role` parameter. `main` uses the returned index to print the welcome message and to pass the right `User` to `userMenu`, and uses the role to decide between `adminMenu()` and `userMenu()`.

### `void printRandomRecipe()`

Takes nothing and returns nothing. If there are no recipes it prints `No recipes available.` and returns. Otherwise it calls `srand(time(0))`, picks `rand() % recipeCount`, prints `Here's a random recipe for you to try:` and calls `displayRecipe` on the chosen one. Called by admin option 3.

### `void addRecipe()`

Takes nothing and returns nothing. Creates a local `Recipe r`, sets `r.id = recipeCount + 1`, calls `cin.ignore()`, then reads the name with `getline`. It reads the ingredient count in a loop that parses the line with `stringstream` and retries until the value is between 1 and 10, reads one `getline` per ingredient into `r.ingredients[i]`, reads the instructions with `getline`, reads the cooking time in a loop until it parses and is greater than 0, and reads the difficulty in a loop until it is `Easy`, `Medium` or `Hard`. It stores the recipe at `recipes[recipeCount++]` and prints `Recipe added successfully!`

It is called only by admin option 1.

### `void editRecipe()`

Takes nothing and returns nothing. Reads a recipe id with `getline` plus `stringstream`, retrying until the line parses as a number, then loops over `recipes` looking for that id. When it finds it, it prompts for the name, the ingredient count, each ingredient, the instructions, the cooking time and the difficulty, showing the current value in brackets for each one, and validates the count, the time and the difficulty the same way `addRecipe` does. It prints `Recipe updated successfully!` and breaks out of the loop, so only the first match is edited. If the loop finishes without a match it prints `Recipe not found.`

Called only by admin option 4.

### `void deleteRecipe()`

Takes nothing and returns nothing. Reads an id the same way, searches for it, and on a match shifts every recipe after it one slot to the left (`recipes[j] = recipes[j + 1]`), decreases `recipeCount` and prints `Recipe deleted successfully!`. Without a match it prints `Recipe not found.`

Called only by admin option 5. The ids of the recipes are not renumbered, and a deleted id is never reused by the shift.

### `void viewFavorites(const User& user)`

Takes the logged-in user by const reference, so the list is read but not changed. If `favoriteCount` is 0 it prints `No favorite recipes yet.` and returns. Otherwise it walks the saved ids and, for each one, loops over `recipes` until it finds a matching id and calls `displayRecipe` on it. Ids with no matching recipe are skipped.

Called only by user option 4.

### `void addToFavorites(User& user)`

Takes the logged-in user by reference, because it changes the user's favorites and those changes have to survive the call. It reads a recipe id, checks that some recipe has that id, and on a match stores the id at `user.favoriteRecipeIDs[user.favoriteCount++]` and prints `Recipe added to favorites!`. Without a match it prints `Recipe not found.`

Called only by user option 3. There is no duplicate check and no limit check.

### `void searchRecipes()`

Takes nothing and returns nothing. Prints the four-way submenu, reads a choice between 1 and 4, and then runs one of four searches, all of them reading their input with `getline`:

- By name: `recipes[i].name.find(name) != string::npos`, a case-sensitive substring match.
- By available ingredients: reads a count between 1 and 10 and that many ingredient names, then for each recipe checks every one of its ingredients against the list. A recipe matches only if all of its ingredients are found; any missing one marks it as not makeable.
- By excluded ingredients: reads a count and names, then for each recipe checks whether any ingredient appears in the excluded list. Recipes with none are printed.
- By difficulty: reads a level until it is `Easy`, `Medium` or `Hard`, then prints every recipe at that level.

Every match is printed with `displayRecipe`. If no recipe matched it prints `No matching recipes found.` Called only by user option 2.

### `void adminMenu()`

Takes nothing and returns nothing. Runs a `do ... while (choice != 7)` loop that prints the seven admin options, reads the choice with `getline` and `stringstream` and retries until it is between 1 and 7, then dispatches with a `switch`: 1 `addRecipe`, 2 `displayRecipes`, 3 `printRandomRecipe`, 4 `editRecipe`, 5 `deleteRecipe`, 6 `categorizeMealsByCalories`, 7 `logout`. When the choice is 7 the loop ends and the function returns to the main menu.

Called from `main` after a successful login by an account whose role is `admin`.

### `void userMenu(User& currentUser)`

Takes the logged-in user by reference, so favorites added inside the menu belong to that account. Runs a `do ... while (choice != 5)` loop with five options: 1 `displayRecipes`, 2 `searchRecipes`, 3 `addToFavorites(currentUser)`, 4 `viewFavorites(currentUser)`, 5 `logout`. The choice is validated between 1 and 5 in the same way. It returns to the main menu when the choice is 5.

Called from `main` after a successful login by an account whose role is not `admin`.

### `int main()`

Calls `addSampleRecipes()` and `addSampleMeals()`, then adds the admin account with `users[userCount++] = { "admin", "admin123", "admin" }`, and prints the banner with the credentials.

It then runs the main loop: print the three main options, read the choice with `getline` and `stringstream` until it is between 1 and 3, and act on it. Option 1 calls `signUp()`. Option 2 calls `login(role)`; if the returned index is not -1 it prints `Login successful! Welcome, <username>!` and opens `adminMenu()` or `userMenu(users[userIndex])` depending on the role, otherwise it prints `Invalid username or password.` Option 3 prints the goodbye line and breaks the loop.

Returns 0 at the end.

## How the pieces fit

`main` owns the three global arrays and the menu loop. `signUp` and `login` work on the users array and hand `main` either an index or -1. `main` passes the logged-in `User` by reference into `userMenu`, which passes it on to `addToFavorites` and `viewFavorites`, which is how favorites stay attached to the right account. The recipe array is shared by both menus: the admin menu changes it through `addRecipe`, `editRecipe` and `deleteRecipe`, and the user menu reads it through `displayRecipes`, `searchRecipes` and `printRandomRecipe`. `displayRecipe` is the one formatting function everyone uses.

## Build and run

```
g++ -std=c++17 -o recipe_manager recipe_manager.cpp
./recipe_manager
```

It builds with no errors and no warnings at the default warning level. With `-Wall -Wextra` there is one warning, about `favoriteRecipeIDs` being left uninitialised when the admin account is created; it is harmless because `favoriteCount` is 0.

On Windows, build the same way with MinGW and run `recipe_manager.exe`. The program uses no platform-specific headers, so it runs on Windows, Linux and macOS.

At the first screen, log in with `admin` / `admin123` to see the admin menu, or use Sign Up to make an account and pick the `user` role.

## Known limitations

- Nothing is saved. Accounts, recipes and favorites live in the arrays and are gone when the program closes.
- The capacities are fixed: 100 users, 100 recipes, 100 favorites per user, 10 ingredients per recipe, and no function checks whether a limit has been reached.
- Passwords are stored and compared as plain text.
- Sign Up accepts a username that already exists, so two accounts can have the same name and login will always find the first one.
- A new recipe's id is `recipeCount + 1`. After a delete the count drops, so a new recipe can get an id that another recipe already has. Since favorites store ids, a favorite can then point at the wrong recipe.
- Add Recipe calls `cin.ignore()` before reading the name, which eats the first character of the name you type. Running it with the name `TestDish` stores `estDish`.
- After Sign Up and after Login, the newline left over by `cin >>` makes the next menu print `Invalid choice` once before it reads the real choice.
- Edit Recipe writes every field from a fresh `getline`, so pressing Enter on a field clears it. There is no way to keep the old value without retyping it.
- Ingredient searches compare strings exactly and are case sensitive, so `tomato` does not match `2 tomatoes` and `Tomato` does not match `tomato`.
- There is no way to add, edit or delete meals. The calorie report only ever covers the five sample meals.
- There is no way to remove a recipe from favorites.
- Only admins can add, edit or delete recipes; a user account has no path to create anything.
- The main menu is the only way out of the program. Logging out of either menu returns to it.
- Everything the program prints is in English and there is no option to change that.
