#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// Define Card structure
struct Card {
    string suit;
    string rank;
    int value;
};

// Define Player structure
struct Player {
    string name;
    int score = 0;
};

// Suits and ranks used to build deck
string suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

// Function to create the deck
void initializeDeck(Card deck[]) {
    int index = 0;
    for (int i = 0; i < 4; i++) { // for each suit
        for (int j = 0; j < 13; j++) { // for each rank
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            deck[index].value = j + 2; // 2 to 14
            index++;
        }
    }
}

// Fisher-Yates Shuffle
void shuffleDeck(Card deck[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(deck[i], deck[j]);
    }
}

// Display player’s card options
void showHand(Card hand[], int size) {
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << hand[i].rank << " of " << hand[i].suit << "\n";
    }
}

// Determine winner of round and update scores
void playRound(Card playerCard, Card cpuCard, Player& player, Player& cpu) {
    cout << player.name << " played: " << playerCard.rank << " of " << playerCard.suit << "\n";
    cout << cpu.name << " played: " << cpuCard.rank << " of " << cpuCard.suit << "\n";

    if (playerCard.value > cpuCard.value) {
        cout << player.name << " wins the round!\n";
        player.score++;
    } else if (cpuCard.value > playerCard.value) {
        cout << cpu.name << " wins the round!\n";
        cpu.score++;
    } else {
        cout << "It's a tie!\n";
    }

    cout << "Score: " << player.name << " " << player.score << " - "
         << cpu.name << " " << cpu.score << "\n\n";
}

int main() {
    srand(time(0)); // seed for random shuffle

    Card deck[52];
    initializeDeck(deck);
    shuffleDeck(deck, 52);

    Player player = {"You"};
    Player cpu = {"Computer"};

    int round = 0;
    for (int i = 0; i + 3 < 52; ) {
        // Ensure enough cards are left
        if (i + 3 >= 52) break;

        // Player chooses one from 3, CPU gets the 4th
        Card playerOptions[3] = {deck[i], deck[i+1], deck[i+2]};
        Card cpuCard = deck[i+3];

        cout << "=== Round " << ++round << " ===\n";
        showHand(playerOptions, 3);

        int choice;
        cout << "Choose a card (1-3): ";
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Please enter 1, 2, or 3: ";
        }

        playRound(playerOptions[choice - 1], cpuCard, player, cpu);

        i += 4; // Move to next set of cards
    }

    // Final Result
    cout << "=== Game Over ===\n";
    if (player.score > cpu.score) {
        cout << player.name << " wins the game!\n";
    } else if (cpu.score > player.score) {
        cout << cpu.name << " wins the game!\n";
    } else {
        cout << "It's a tie game!\n";
    }

    return 0;
}
