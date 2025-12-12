/* You’ve inherited a tiny text mini‑game called Math Arena.
 * A grumpy goblin challenges the player to simple math duels. 
 * Unfortunately, the code is crawling with bugs. 
 * Your job: debug it into a playable game and then add one small feature.
 */

/* The game rules :
    * Player starts with 3 lives and 0 points.
    * Each round presents a random problem using + , -, or *with small integers
    * Player types an integer answer.
    * Correct: gain points, advance to next round.Incorrect : lose a life.
    * Game ends when lives run out or the player quits.
*/

/* AFTER you debug, chose one of these features and implement it:
    * Combo Streak: +2 bonus points for each consecutive correct aswer, reset streak on a miss
    * Random praise or insults: Choose random insults/praise depending on correctness of answers
    * Difficuly ramp: After the user has played 5 more rounds, increase the difficulty buy increasing 
    *                   the max passed to generateRandom
    * Score ranking: Based on score, print a title: Math Apprentice (0-5), Math Knight (6-10), Math Champ(11+)
*/

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
using namespace std;



 // ------------------------------------------------------------
// Function: getRandom
// Purpose: Generate a random number between 1 and max (inclusive)
// Input: int max - the largest number that can be generated
// Output: int - a random number between 1 and max
// ------------------------------------------------------------
int getRandom(int max) {
    return rand() % max+1; 
}

// ------------------------------------------------------------
// Function: askQuestion
// Purpose: Generate a random math question, display it, and return true if player was correct
// Input: None
// Output: bool - true if answer is correct, false otherwise 
// ------------------------------------------------------------
bool ask_question() {
    //get two random numbers between 1-10 for the math equation
    int a = getRandom(10); 
    int b = getRandom(10);

    //generate a random number between 1-4 to pick randomly
    // if it is addition (1), subtraction(2), mutiplication (3)
    // or division (4)
    int op_choice = getRandom(4); 
    char op; // hold the correct operator (+,-,* or /) for display
    double correct; //calculate correct answer
    if (op_choice == 1) {
        op = '+';
        correct = a + b; //calculate correct answer
    }
    else if (op_choice == 2) {
        op = '-';
        correct = a - b; //calculate correct answer
    }
    else if (op_choice == 3) {
        op = '*';
        correct = a * b; //calculate correct answer
    }
    else if (op_choice == 4) {
        op = '/';
        correct = a / b; //calculate correct answer
    }

    double answer; // variable to hold user answer

    //display math question and read in answer
    cout << "A grumpy goblin snarls: Solve: " << a << " " << op << " " << b << " = ?\n> ";
    cin >> answer;

    //check to see if the answer is right or not
    if (answer == correct) {
        cout << "Goblin grunts: Hmph. Correct, I guess.\n";
        return true;
    }
    else {
        cout << "Goblin cackles: Wrong! The answer was " << correct << ".\n";
        return false;
    }
}

// ------------------------------------------------------------
// Function: void scoreRanking
// Purpose: will show a title based on the score.
// Input: None
// Output: the rank, Math Apprentice (0-5), Math Knight (6-10), Math Champ(11+)
// ------------------------------------------------------------
void scoreRanking(int score) {
    if (score <= 5) {
        cout << "Your rank is Math Apprentice!" << endl;
    }
    else if (score <= 10) {
        cout << "Your rank is Math Knight!" << endl;
    }
    else if (score >= 11) {
        cout << "Your rank is Math champ!" << endl;
    }

}

// ------------------------------------------------------------
// Function: printHeader
// Purpose: Display the current game status header
// Input: int score, int lives, int round
// Output: None (prints to console)
// ------------------------------------------------------------
void printHeader(int score, int lives, int round) {
    cout << "\n=== MATH ARENA ===\n";
    cout << "Score: " << score << " Lives: " << lives << " Round: " << round << "\n";
    scoreRanking(score);
}

// ------------------------------------------------------------
// Function: askToQuit
// Purpose: Ask the player if they want to quit the game
// Input: None
// Output: bool - true if the player wants to quit, false if not
// ------------------------------------------------------------
bool askToQuit() {
    cout << "Enter q if you want to quit the game. Any other character to continue.\n";
    string answer;
    cin >> answer; 
    if (answer == "q") {
        return true;
    }
    else {
        return false;
    }
}



int main() {
    srand(time(0)); //seed random number generator

    bool quit; //variable to use to keep track of if user wants to quit
    int score = 0;
    int lives = 3;
    int round = 0;
    bool correct = true;
   
    cout << "Welcome to Math Arena!\n";


    while (lives > 0) {

        round++; 


        printHeader(score, lives, round);
        quit = askToQuit();
        if (quit) {
            break; //get out of the game loop
        }


        correct = ask_question();


        if (correct) {
            score = score + 1;
        }
        else {
            lives = lives - 1;
        }


        if (lives == 0) {
            cout << "\nYou stumble out of the arena… for now.\n";
        }
    }

    cout << "\nFinal score: " << score << ". Thanks for playing!\n";
    scoreRanking(score);
    return 0;

}
