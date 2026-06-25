/*=========================================================
 BACCARAT - Casino Card Game
 OOP Implementation in C++
=========================================================*/

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────
// CLASS: Card
// ─────────────────────────────────────────
class Card {
private:
    int value;
    string suit;

public:
    Card(int v, string s) : value(v), suit(s) {}

    int getScore() const {
        return value % 10;
    }

    void display() const {
        cout << suit << "-" << value;
    }
};

// ─────────────────────────────────────────
// CLASS: Deck
// ─────────────────────────────────────────
class Deck {
private:
    vector<Card> cards;
    int top;

public:
    Deck() : top(0) {
        string suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
        for (const string& s : suits)
            for (int v = 1; v <= 10; v++)
                cards.push_back(Card(v, s));
        shuffle();
    }

    void shuffle() {
        srand(time(NULL));
        random_shuffle(cards.begin(), cards.end());
        top = 0;
    }

    Card deal() {
        if (top >= (int)cards.size()) {
            shuffle();
        }
        return cards[top++];
    }
};

// ─────────────────────────────────────────
// CLASS: Hand
// ─────────────────────────────────────────
class Hand {
private:
    vector<Card> cards;

public:
    void addCard(Card c) {
        cards.push_back(c);
    }

    int getScore() const {
        int total = 0;
        for (const Card& c : cards)
            total += c.getScore();
        return total % 10;
    }

    bool isNatural() const {
        return cards.size() == 2 && (getScore() == 8 || getScore() == 9);
    }

    void display() const {
        for (int i = 0; i < (int)cards.size(); i++) {
            cards[i].display();
            if (i < (int)cards.size() - 1) cout << ", ";
        }
        cout << "  [Score: " << getScore() << "]" << endl;
    }

    void clear() {
        cards.clear();
    }
};

// ─────────────────────────────────────────
// CLASS: Player
// ─────────────────────────────────────────
class Player {
private:
    string name;
    int balance;
    int currentBet;

public:
    Player(string n, int b) : name(n), balance(b), currentBet(0) {}

    string getName() const { return name; }
    int getBalance() const { return balance; }

    bool placeBet(int bet) {
        if (bet > balance || bet <= 0) return false;
        currentBet = bet;
        return true;
    }

    void win() {
        balance += currentBet;
        cout << "YOU WIN! +" << currentBet << endl;
    }

    void lose() {
        balance -= currentBet;
        cout << "YOU LOSE! -" << currentBet << endl;
    }

    void draw() {
        cout << "IT'S A TIE! Bet returned." << endl;
    }

    bool isBroke() const { return balance <= 0; }
};

// ─────────────────────────────────────────
// CLASS: Game
// ─────────────────────────────────────────
class Game {
private:
    Deck deck;
    Hand bankerHand;
    Hand playerHand;
    Player* player;

    void displayHands() {
        cout << "\nBANKER: "; bankerHand.display();
        cout << "PLAYER: "; playerHand.display();
    }

    void determineWinner(int decision) {
        int b = bankerHand.getScore();
        int p = playerHand.getScore();

        cout << "\n==============================\n";
        if (b > p) {
            cout << "BANKER WINS!\n";
            if (decision == 1) player->win();
            else player->lose();
        } else if (p > b) {
            cout << "PLAYER WINS!\n";
            if (decision == 2) player->win();
            else player->lose();
        } else {
            cout << "TIE GAME!\n";
            player->draw();
        }
        cout << "Balance: PHP " << player->getBalance() << "\n";
        cout << "==============================\n";
    }

public:
    Game(Player* p) : player(p) {}

    void playRound() {
        bankerHand.clear();
        playerHand.clear();

        // Get bet
        int bet, decision;
        cout << "\nBalance: PHP " << player->getBalance() << endl;
        cout << "1-BANKER  2-PLAYER\nChoose your bet: ";
        while (!(cin >> decision) || decision < 1 || decision > 2) {
            cin.clear();
            cout << "Invalid. Choose 1 or 2: ";
        }

        cout << "Place your bet (PHP): ";
        while (!(cin >> bet) || !player->placeBet(bet)) {
            cin.clear();
            cout << "Invalid bet. Try again: ";
        }

        // Deal 2 cards each
        bankerHand.addCard(deck.deal());
        bankerHand.addCard(deck.deal());
        playerHand.addCard(deck.deal());
        playerHand.addCard(deck.deal());

        displayHands();

        // Natural win check
        if (bankerHand.isNatural() || playerHand.isNatural()) {
            cout << "NATURAL WIN!\n";
        } else {
            // Draw third card
            bankerHand.addCard(deck.deal());
            playerHand.addCard(deck.deal());
            cout << "\nAfter third card:\n";
            displayHands();
        }

        determineWinner(decision);
    }

    void run() {
        system("Color 2F");
        cout << "==============================\n";
        cout << "  WELCOME TO VIRTUAL BACCARAT \n";
        cout << "==============================\n";

        char play;
        do {
            if (player->isBroke()) {
                cout << "Insufficient funds! Game over.\n";
                break;
            }
            playRound();
            cout << "\nPLAY AGAIN? (Y/N): ";
            cin >> play;
        } while (play == 'Y' || play == 'y');

        cout << "\nThanks for playing, " << player->getName() << "!\n";
        cout << "Final Balance: PHP " << player->getBalance() << endl;
    }
};

// ─────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────
int main() {
    string name;
    cout << "Enter your name: ";
    getline(cin, name);
    cout << "Good evening, " << name << "!\n";

    Player player(name, 10000);
    Game game(&player);
    game.run();

    return 0;
}
