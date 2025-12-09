#include <iostream>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <termios.h> // getch
#include <unistd.h>
#include <nlohmann/json.hpp> // Build save system
#include <fstream>

using json = nlohmann::json;
using namespace std;

// --- getch() function for instant key input ---
char getch() {
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    char c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}

// --- Forward declaration ---
class Enemy;

// --- Player class ---
class Player {
public:
    int health;
    int strength;
    int speed = rand() % 20 + 1;
    int balance = 0;
    int value;

    Player(int h=100, int s=10) : health(h), strength(s) {}

    void attack(Enemy& enemy);
    void take_damage(int dmg);
    bool run(const Enemy& enemy);        // UPDATED
    void add_reward(const Enemy& enemy); // UPDATED
    void subtract_balance();             // ADDED
    void restore_health(int value);
};



// --- Enemy class ---
class Enemy {
public:
    int health;
    int strength;
    int speed = rand() % 20 + 1;
    int reward = rand() % 85 + 1;
    Enemy(int h=100, int s=8) : health(h), strength(s) {}

    void attack(Player& player);
    void take_damage(int dmg);
};

// --- Implement Player methods ---
void Player::attack(Enemy& enemy) {
    int damage = strength / 2 + rand() % 10;
    cout << "You attack for " << damage << " damage!" << endl;
    enemy.take_damage(damage);
}

void Player::take_damage(int dmg) {
    health -= dmg;
    if (health < 0) health = 0;
}

bool Player::run(const Enemy& enemy) {
    return speed > enemy.speed;
}

void Player::add_reward(const Enemy& enemy) {
    balance += enemy.reward / 2 + 5;
    cout << "Your balance is: " << balance << "!" << endl;
}

void Player::subtract_balance() {
    balance -= balance / 3 + 5;
    cout << "You lost.. your balance is: " << balance << "..." << endl;
}


// --- Implement Enemy methods ---
void Enemy::attack(Player& player) {
    int damage = strength / 2 + rand() % 10;
    cout << "Enemy attacks for " << damage << " damage!" << endl;
    player.take_damage(damage);
}

void Enemy::take_damage(int dmg) {
    health -= dmg;
    if (health < 0) health = 0;
}

void Player::restore_health(int value) {
    int value;
    health += value - health


}
// Save system

void save(const Player& player, const std::string& filename = "save.json") {
    json j;
    j["health"] = player.health;
    j["speed"] = player.speed;
    j["strength"] = player.strength;
    j["balance"] = player.balance;

    std::ofstream saveFile(filename);
    if (!saveFile.is_open()) {
        std::cout << "Failed to open save file!\n";
        return;
    }
    saveFile << j.dump(4);
}

void load(Player& player, const std::string& filename = "save.json") {
    json j;
    std::ifstream loadFile(filename);
    if (!loadFile.is_open()) {
        std::cout << "Save file not found!\n";
        return;
    }

    loadFile >> j;

    player.health = j["health"];
    player.speed = j["speed"];
    player.strength = j["strength"];
    player.balance = j["balance"];
}



// --- Main function ---
int main() {
    srand(time(0)); // initialize random

    Player player;
    Enemy enemy;
    cout << "Battle start!" << endl;
    int value;

    bool running = true;
    load(player);
    while (running) {
        // PLAYER TURN
        cout << "\nPress 'x' to attack, 'c' to run: ";
        char key = getch();
        cout << key << endl;


        // Attack (deal damage)
        if (key == 'x' || key == 'X') {
            player.attack(enemy);
        }

        // Escape (flee)
        else if (key == 'c' || key == 'C') {
            bool flee = player.run(enemy);

            if (flee == true) {
              cout << "You escaped successfully!" << endl;
              break;
            } else {
              cout << "You couldn't escape.. Your enemy had " << enemy.speed << " units of speed while you had " << player.speed << " sorry..!" << endl;
              enemy.attack(player);
            }

            continue;
        }
        else {
            cout << "Invalid input!" << endl;
            continue;
        }

        if (enemy.health <= 0) {
            cout << "Enemy defeated! You win!" << endl;
            player.add_reward(enemy);
            player.restore_health(100);
            save(player);

            break;
        }

        // ENEMY TURN
        enemy.attack(player);

        if (player.health <= 0) {
            cout << "You have been defeated!" << endl;

            break;
        }

        // Show current health
        cout << "Your health: " << player.health
             << " | Enemy health: " << enemy.health << endl;
    }

    cout << "Battle over!" << endl;
    return 0;
}
