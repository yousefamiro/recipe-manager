// Yousef Amir Imam

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <sstream>
using namespace std;

struct User {
    string username;
    string password;
    string role;
    int favoriteCount = 0;
    int favoriteRecipeIDs[100];
};

struct Recipe {
    int id;
    string name;
    string ingredients[10];
    int ingredientCount;
    string instructions;
    int cookingTime;
    string difficultyLevel;
};

struct Meal {
    string name;
    string ingredients;
    int calories;
};

User users[100];
int userCount = 0;

Recipe recipes[100];
int recipeCount = 0;

Meal meals[100];
int mealCount = 0;
void addSampleRecipes() {

    recipes[recipeCount++] = {
        1,
        "Pasta with Tomato Sauce",
        {"250g pasta", "2 cups tomato sauce", "1/2 cup grated cheese", "1 tbsp olive oil"},
        4,
        "1. Cook pasta according to package instructions.\n2. Heat tomato sauce in a pan.\n3. Drain pasta and mix with sauce.\n4. Top with cheese and serve.",
        20,
        "Easy"
    };

   
    recipes[recipeCount++] = {
        2,
        "Green Salad",
        {"1 head lettuce", "2 tomatoes", "1 cucumber", "1/4 onion", "3 tbsp olive oil", "1 tbsp lemon juice"},
        6,
        "1. Wash and chop all vegetables.\n2. Mix in a large bowl.\n3. Whisk together oil and lemon juice.\n4. Pour dressing over salad and toss.",
        15,
        "Easy"
    };

    
    recipes[recipeCount++] = {
        3,
        "Grilled Chicken",
        {"4 chicken breasts", "2 tbsp olive oil", "1 tsp salt", "1/2 tsp black pepper", "1 tsp garlic powder"},
        5,
        "1. Preheat grill to medium-high.\n2. Rub chicken with oil and seasonings.\n3. Grill for 6-7 minutes per side.\n4. Let rest 5 minutes before serving.",
        25,
        "Medium"
    };
}

void addSampleMeals() {
    meals[mealCount++] = { "Chicken Salad", "Chicken, Lettuce, Tomato", 350 };
    meals[mealCount++] = { "Beef Burger", "Beef, Bun, Cheese", 550 };
    meals[mealCount++] = { "Fruit Smoothie", "Banana, Milk, Honey", 200 };
    meals[mealCount++] = { "Vegetable Soup", "Carrots, Potatoes, Onions", 180 };
    meals[mealCount++] = { "Pasta Carbonara", "Pasta, Eggs, Bacon", 650 };
}

void displayRecipe(const Recipe& r) {
    cout << "\nID: " << r.id << "\n";
    cout << "Name: " << r.name << "\n";
    cout << "Ingredients: ";
    for (int i = 0; i < r.ingredientCount; i++) {
        if (i > 0) cout << ", ";
        cout << r.ingredients[i];
    }
    cout << "\nTime: " << r.cookingTime << " minutes\n";
    cout << "Difficulty: " << r.difficultyLevel << "\n";
    cout << "Instructions: " << r.instructions << "\n";
    cout << "----------------------------------------\n";
}

void displayRecipes() {
    if (recipeCount == 0) {
        cout << "\nNo recipes found.\n";
        return;
    }

    cout << "\n====== Available Recipes (" << recipeCount << ") ======\n";
    for (int i = 0; i < recipeCount; i++) {
        cout << "[" << i + 1 << "] ";
        displayRecipe(recipes[i]);
    }
}


void categorizeMealsByCalories() {
    Meal low[100], medium[100], high[100];
    int lowCount = 0, mediumCount = 0, highCount = 0;

    for (int i = 0; i < mealCount; i++) {
        if (meals[i].calories < 300) {
            low[lowCount++] = meals[i];
        }
        else if (meals[i].calories <= 500) {
            medium[mediumCount++] = meals[i];
        }
        else {
            high[highCount++] = meals[i];
        }
    }

    cout << "\n====== Low Calorie Meals (<300) ======\n";
    for (int i = 0; i < lowCount; i++) {
        cout << "Name: " << low[i].name << "\n";
        cout << "Ingredients: " << low[i].ingredients << "\n";
        cout << "Calories: " << low[i].calories << "\n";
        cout << "----------------------------------------\n";
    }

    cout << "\n====== Medium Calorie Meals (300-500) ======\n";
    for (int i = 0; i < mediumCount; i++) {
        cout << "Name: " << medium[i].name << "\n";
        cout << "Ingredients: " << medium[i].ingredients << "\n";
        cout << "Calories: " << medium[i].calories << "\n";
        cout << "----------------------------------------\n";
    }

    cout << "\n====== High Calorie Meals (>500) ======\n";
    for (int i = 0; i < highCount; i++) {
        cout << "Name: " << high[i].name << "\n";
        cout << "Ingredients: " << high[i].ingredients << "\n";
        cout << "Calories: " << high[i].calories << "\n";
        cout << "----------------------------------------\n";
    }
}


void logout() {
    cout << "\nYou have been logged out.\n";
}


bool signUp() {
    User newUser;
    cout << "\nSign Up\nUsername: ";
    cin >> newUser.username;

    cout << "Password: ";
    cin >> newUser.password;

    while (true) {
        cout << "Role (admin/user): ";
        cin >> newUser.role;
        if (newUser.role == "admin" || newUser.role == "user") {
            break;
        }
        cout << "Invalid role. Please enter 'admin' or 'user'.\n";
    }

    users[userCount++] = newUser;
    cout << "Account created successfully!\n";
    return true;
}


int login(string& role) {
    string username, password;
    cout << "\nLogin\nUsername: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    for (int i = 0; i < userCount; i++) {
        if (users[i].username == username && users[i].password == password) {
            role = users[i].role;
            return i;
        }
    }
    return -1;
}


void printRandomRecipe() {
    if (recipeCount == 0) {
        cout << "No recipes available.\n";
        return;
    }

    srand(time(0));
    int randomIndex = rand() % recipeCount;

    cout << "\nHere's a random recipe for you to try:\n";
    displayRecipe(recipes[randomIndex]);
}


void addRecipe() {
    Recipe r;
    r.id = recipeCount + 1;

    cin.ignore();
    cout << "\nRecipe Name: ";
    getline(cin, r.name);

    string input;
    while (true) {
        cout << "Number of ingredients (1-10): ";
        getline(cin, input);
        stringstream ss(input);
        if (ss >> r.ingredientCount && r.ingredientCount >= 1 && r.ingredientCount <= 10) {
            break;
        }
        cout << "Please enter a number between 1 and 10.\n";
    }

    for (int i = 0; i < r.ingredientCount; i++) {
        cout << "Ingredient " << i + 1 << ": ";
        getline(cin, r.ingredients[i]);
    }

    cout << "Instructions: ";
    getline(cin, r.instructions);

    while (true) {
        cout << "Cooking Time (in minutes): ";
        getline(cin, input);
        stringstream ss(input);
        if (ss >> r.cookingTime && r.cookingTime > 0) {
            break;
        }
        cout << "Please enter a positive number.\n";
    }

    while (true) {
        cout << "Difficulty Level (Easy/Medium/Hard): ";
        getline(cin, r.difficultyLevel);
        if (r.difficultyLevel == "Easy" || r.difficultyLevel == "Medium" || r.difficultyLevel == "Hard") {
            break;
        }
        cout << "Please enter Easy, Medium, or Hard.\n";
    }

    recipes[recipeCount++] = r;
    cout << "\nRecipe added successfully!\n";
}


void editRecipe() {
    string input;
    int id;

    cout << "\nEnter Recipe ID to edit: ";
    while (true) {
        getline(cin, input);
        stringstream ss(input);
        if (ss >> id) {
            break;
        }
        cout << "Invalid input. Please enter a number: ";
    }

    bool found = false;
    for (int i = 0; i < recipeCount; i++) {
        if (recipes[i].id == id) {
            found = true;

            cout << "Editing Recipe ID " << id << ":\n";
            cout << "New Recipe Name (" << recipes[i].name << "): ";
            getline(cin, recipes[i].name);
            while (true) {
                cout << "Number of ingredients (" << recipes[i].ingredientCount << "): ";
                getline(cin, input);
                stringstream ss(input);
                if (ss >> recipes[i].ingredientCount && recipes[i].ingredientCount >= 1 && recipes[i].ingredientCount <= 10) {
                    break;
                }
                cout << "Please enter between 1 and 10.\n";
            }

            for (int j = 0; j < recipes[i].ingredientCount; j++) {
                cout << "Ingredient " << j + 1 << ": ";
                getline(cin, recipes[i].ingredients[j]);
            }

            cout << "Instructions (" << recipes[i].instructions << "): ";
            getline(cin, recipes[i].instructions);

            while (true) {
                cout << "Cooking Time (" << recipes[i].cookingTime << " minutes): ";
                getline(cin, input);
                stringstream ss(input);
                if (ss >> recipes[i].cookingTime && recipes[i].cookingTime > 0) {
                    break;
                }
                cout << "Please enter a positive number.\n";
            }

            while (true) {
                cout << "Difficulty Level (" << recipes[i].difficultyLevel << "): ";
                getline(cin, recipes[i].difficultyLevel);
                if (recipes[i].difficultyLevel == "Easy" || recipes[i].difficultyLevel == "Medium" || recipes[i].difficultyLevel == "Hard") {
                    break;
                }
                cout << "Please enter Easy, Medium, or Hard.\n";
            }

            cout << "\nRecipe updated successfully!\n";
            break;
        }
    }

    if (!found) {
        cout << "Recipe not found.\n";
    }
}


void deleteRecipe() {
    string input;
    int id;

    cout << "\nEnter Recipe ID to delete: ";
    while (true) {
        getline(cin, input);
        stringstream ss(input);
        if (ss >> id) {
            break;
        }
        cout << "Invalid input. Please enter a number: ";
    }

    bool found = false;
    for (int i = 0; i < recipeCount; i++) {
        if (recipes[i].id == id) {
            found = true;
            for (int j = i; j < recipeCount - 1; j++) {
                recipes[j] = recipes[j + 1];
            }
            recipeCount--;
            cout << "\nRecipe deleted successfully!\n";
            break;
        }
    }

    if (!found) {
        cout << "Recipe not found.\n";
    }
}


void viewFavorites(const User& user) {
    if (user.favoriteCount == 0) {
        cout << "\nNo favorite recipes yet.\n";
        return;
    }

    cout << "\nYour Favorite Recipes:\n";
    for (int i = 0; i < user.favoriteCount; i++) {
        for (int j = 0; j < recipeCount; j++) {
            if (recipes[j].id == user.favoriteRecipeIDs[i]) {
                displayRecipe(recipes[j]);
                break;
            }
        }
    }
}


void addToFavorites(User& user) {
    string input;
    int id;

    cout << "\nEnter Recipe ID to add to favorites: ";
    while (true) {
        getline(cin, input);
        stringstream ss(input);
        if (ss >> id) {
            break;
        }
        cout << "Invalid input. Please enter a number: ";
    }

    bool found = false;
    for (int i = 0; i < recipeCount; i++) {
        if (recipes[i].id == id) {
            found = true;
            user.favoriteRecipeIDs[user.favoriteCount++] = id;
            cout << "\nRecipe added to favorites!\n";
            break;
        }
    }

    if (!found) {
        cout << "Recipe not found.\n";
    }
}

void searchRecipes() {
    string input;
    int choice;

    cout << "\nSearch Recipes by:\n";
    cout << "1. Name\n2. Available Ingredients\n";
    cout << "3. Excluded Ingredients\n4. Difficulty Level\n";
    cout << "Enter your choice: ";

    while (true) {
        getline(cin, input);
        stringstream ss(input);
        if (ss >> choice && choice >= 1 && choice <= 4) {
            break;
        }
        cout << "Invalid choice. Please enter 1-4: ";
    }

    bool found = false;
    if (choice == 1) {
        string name;
        cout << "Enter recipe name to search: ";
        getline(cin, name);

        for (int i = 0; i < recipeCount; i++) {
            if (recipes[i].name.find(name) != string::npos) {
                displayRecipe(recipes[i]);
                found = true;
            }
        }
    }
    else if (choice == 2) {
        int n;
        cout << "Enter number of available ingredients (1-10): ";
        while (true) {
            getline(cin, input);
            stringstream ss(input);
            if (ss >> n && n >= 1 && n <= 10) {
                break;
            }
            cout << "Invalid number. Please enter 1-10: ";
        }

        string available[10];
        for (int i = 0; i < n; i++) {
            cout << "Ingredient " << i + 1 << ": ";
            getline(cin, available[i]);
        }

        for (int i = 0; i < recipeCount; i++) {
            bool canMake = true;
            for (int j = 0; j < recipes[i].ingredientCount; j++) {
                bool foundIngredient = false;
                for (int k = 0; k < n; k++) {
                    if (recipes[i].ingredients[j] == available[k]) {
                        foundIngredient = true;
                        break;
                    }
                }
                if (!foundIngredient) {
                    canMake = false;
                    break;
                }
            }
            if (canMake) {
                displayRecipe(recipes[i]);
                found = true;
            }
        }
    }
    else if (choice == 3) {
        int n;
        cout << "Enter number of ingredients to exclude (1-10): ";
        while (true) {
            getline(cin, input);
            stringstream ss(input);
            if (ss >> n && n >= 1 && n <= 10) {
                break;
            }
            cout << "Invalid number. Please enter 1-10: ";
        }

        string exclude[10];
        for (int i = 0; i < n; i++) {
            cout << "Ingredient " << i + 1 << ": ";
            getline(cin, exclude[i]);
        }

        for (int i = 0; i < recipeCount; i++) {
            bool hasExcluded = false;
            for (int j = 0; j < recipes[i].ingredientCount; j++) {
                for (int k = 0; k < n; k++) {
                    if (recipes[i].ingredients[j] == exclude[k]) {
                        hasExcluded = true;
                        break;
                    }
                }
                if (hasExcluded) break;
            }
            if (!hasExcluded) {
                displayRecipe(recipes[i]);
                found = true;
            }
        }
    }
    else if (choice == 4) {
        string level;
        while (true) {
            cout << "Enter difficulty level (Easy/Medium/Hard): ";
            getline(cin, level);
            if (level == "Easy" || level == "Medium" || level == "Hard") {
                break;
            }
            cout << "Please enter Easy, Medium, or Hard.\n";
        }

        for (int i = 0; i < recipeCount; i++) {
            if (recipes[i].difficultyLevel == level) {
                displayRecipe(recipes[i]);
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No matching recipes found.\n";
    }
}

void adminMenu() {
    string input;
    int choice;

    do {
        cout << "\nAdmin Menu:\n";
        cout << "1. Add Recipe\n2. View All Recipes\n3. Generate Random Recipe\n";
        cout << "4. Edit Recipe\n5. Delete Recipe\n6. Categorize Meals by Calories\n7. Logout\n";
        cout << "Enter choice: ";

        while (true) {
            getline(cin, input);
            stringstream ss(input);
            if (ss >> choice && choice >= 1 && choice <= 7) {
                break;
            }
            cout << "Invalid choice. Please enter 1-7: ";
        }
        switch (choice) {
        case 1: addRecipe(); break;
        case 2: displayRecipes(); break;
        case 3: printRandomRecipe(); break;
        case 4: editRecipe(); break;
        case 5: deleteRecipe(); break;
        case 6: categorizeMealsByCalories(); break;
        case 7: logout(); break;
        }
    } while (choice != 7);
}


void userMenu(User& currentUser) {
    string input;
    int choice;

    do {
        cout << "\nUser Menu:\n";
        cout << "1. View All Recipes\n2. Search Recipes\n";
        cout << "3. Add Recipe to Favorites\n4. View Favorite Recipes\n5. Logout\n";
        cout << "Enter choice: ";

        while (true) {
            getline(cin, input);
            stringstream ss(input);
            if (ss >> choice && choice >= 1 && choice <= 5) {
                break;
            }
            cout << "Invalid choice. Please enter 1-5: ";
        }

        switch (choice) {
        case 1: displayRecipes(); break;
        case 2: searchRecipes(); break;
        case 3: addToFavorites(currentUser); break;
        case 4: viewFavorites(currentUser); break;
        case 5: logout(); break;
        }
    } while (choice != 5);
}

int main() {
    addSampleRecipes();
    addSampleMeals();

    users[userCount++] = { "admin", "admin123", "admin" };

    cout << "====================================\n";
    cout << "   Welcome to Recipe Manager System\n";
    cout << "====================================\n";
    cout << "Sample recipes and admin account loaded:\n";
    cout << "Username: admin\nPassword: admin123\n\n";

    string input;
    while (true) {
        int choice;
        cout << "Main Menu:\n";
        cout << "1. Sign Up\n2. Login\n3. Exit\n";
        cout << "Choose an option: ";

        while (true) {
            getline(cin, input);
            stringstream ss(input);
            if (ss >> choice && choice >= 1 && choice <= 3) {
                break;
            }
            cout << "Invalid choice. Please enter 1-3: ";
        }

        if (choice == 1) {
            signUp();
        }
        else if (choice == 2) {
            string role;
            int userIndex = login(role);
            if (userIndex != -1) {
                cout << "\nLogin successful! Welcome, " << users[userIndex].username << "!\n";
                if (role == "admin") {
                    adminMenu();
                }
                else {
                    userMenu(users[userIndex]);
                }
            }
            else {
                cout << "\nInvalid username or password.\n";
            }
        }
        else if (choice == 3) {
            cout << "\nThank you for using Recipe Manager. Goodbye!\n";
            break;
        }
    }

    return 0;
}
