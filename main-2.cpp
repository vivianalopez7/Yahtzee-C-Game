
/****************************
 * Program 5: Yahtzee
 * Course: CS 141, Fall 2022, UIC.
 * System: Windows 10 using Clion
 * Student Author: Viviana Lopez
 * Starter code provided by: Dr. Sara Riazi
 * ***************************/


#include <string>
#include <iostream>
#include <stdlib.h>
#include <vector>

using namespace std;


//#################################################################################################


//Creates a class called Dice with public and private data members
class Dice{
private:
    int value; //Creates an int value called value
    bool selectDice; //Creates a bool value called selectDice
public:

    //Randomly assigns a value between from 1 to 6 to the dice.
    void roll(){
        value = rand() % 6 + 1;
    }

    //Returns the die value
    int reveal() {return value;}

    //The autograder will set the values directly instead of calling roll() to avoid randomness!
    void setValue(int value) {this->value = value;}

    //Function that sets the private data member called selectDice equal to the die the user wants to keep which is passed in the parameter
    void setKeepDice (bool select) {
        this -> selectDice = select;
    }

    //Function that returns the value of selectDice
    bool getKeepDice () {return selectDice;}

};


//#################################################################################################


const int HAND_SIZE = 5; //Constant int variable that sets HAND_SIZE equal to 5

//Creates a class called Hand
class Hand {
public:

    //Display the value of the five dice
    void show();

    //Declares a void function called play
    void play();

   //This function returns the address of the randomDiceChoice vector at the integer passed in the parameter
   //Input: integer called diceNum
   //Output: address of the randomDiceChoice vector at the integer passed in the parameter
    Dice* getDice(int diceNum) {
        return &randomDiceChoice.at(diceNum);
    };

    //selection is the string of dice numbers that the player wants to keep.
    //For example, "125" means that player wants to keep the first, second, and fifth dice, and roll the rest.
    void setSelection(string selection);

    //Declares a default constructor
    Hand();

private:
    vector <Dice> randomDiceChoice; //Creates a vector called randomDiceChoice of type Dice class
    vector <int> userDiceSelection; //Creates a vector called userDiceSelection of type int

};


//This is a default constructor of the Hand class. It creates an instance of the class Dice and runs a for loop to push back the new instance into a vector of type Dice.
//Input: none
//Output: none
Hand::Hand(){
    //This for loop runs the roll function and push backs the new instance of Dice into a vector of type Dice as long as the index is less than HAND_SIZE
    for (int i = 0; i < HAND_SIZE; i++) {
        Dice newUserHand; //Makes an instance of Dice called newUserHand
        randomDiceChoice.push_back(newUserHand); //push backs newUserHand into the randomDiceChoice vector
        randomDiceChoice.at(i).setKeepDice(false); //Sets the value in setKeepDice equal to false at the index in randomDiceVector
    }
}


//This function passes a string called selection which is the string of dice numbers that the player wants to keep.
//For example, "125" means that player wants to keep the first, second, and fifth dice, and roll the rest.
//Input: string variable called selection
//Output: none
void Hand::setSelection(string selection) {
    //For loop that goes through the selection parameter size
    for (int i = 0; i < selection.size(); i++){
        int index = selection[i] - '0' - 1; //Sets an int variable equal to selection at i minus the ASCII value of 0 minus 1
        randomDiceChoice.at(index).setKeepDice(true); //Sets the value in setKeepDice equal to true at the index in randomDiceVector
    }
}


//This functions uses a for loop to show the dice value for each iteration.
//Input: none
//Output: displays the values in the reveal function of the Dice class
void Hand::show() {
    //This for loop will run as long as the index value is less than HAND_SIZE and will display the output of the reveal function
    for (int i = 0; i < HAND_SIZE; i++){
        cout << randomDiceChoice.at(i).reveal() << " "; //Reveals the dye value at the randomDiceChoice index
    }
    cout << endl;
}


//Defines a function called play which goes through a for loop to decide if we can roll depending on which index values of the hand the user wanted to keep
//Input: none
//Output: none
void Hand::play(){
    for (int i = 0; i < HAND_SIZE; i++){
        //If the value in getKeepDice at randomDiceChoice index is equal to false, then roll at that index
        if (randomDiceChoice.at(i).getKeepDice() == false){
            randomDiceChoice.at(i).roll();
        }
        randomDiceChoice.at(i).setKeepDice(false); //Sets the value in setKeepDice equal to false at the index in randomDiceVector
    }
}

//######################################################################


//List of rows in the board
const int ONES = 0;
const int TWOS = 1;
const int THREES = 2;
const int FOURS = 3;
const int FIVES = 4;
const int SIXES = 5;
const int THREE_OF_KIND = 6;
const int FOUR_OF_KIND = 7;
const int FULL_HOUSE = 8;
const int SMALL_STRAIGHT = 9;
const int LARGE_STRAIGHT = 10;
const int CHANCE = 11;
const int YAHTZEE = 12;

const int BOARD_SIZE=13;

class Game {

public:
    //This functions updates the scoreArray values depending on the case
    //Input: int variable called row, int variable called diceCounter[], int variable called score, int variable called totalScore, bool variable called threeOfKind, bool variable called fourOfKind, bool variable called fullHouse, bool variable called smallStraight, bool variable called largeStraight, bool variable called yahtzee
    //Output: int variable called score
    int switchCase (int row, int diceCounter[], int score, int totalScore, bool threeOfKind, bool fourOfKind, bool fullHouse, bool smallStraight, bool largeStraight, bool yahtzee){
        switch (row) {
            case ONES:
            case TWOS:
            case THREES:
            case FOURS:
            case FIVES:
            case SIXES:
                scoreArray[row] = diceCounter[row] * (row + 1); //Sets scoreArray at the row value equal to diceCounter at the row value times row plus one
                score = diceCounter[row] * (row + 1); //Sets score equal to diceCounter at the row value times row plus one
                break;
            case THREE_OF_KIND:
                //If the case is THREE_OF_KIND, it will check if threeOfKind, fourOfKind, or yahtzee is true, then it will set scoreArray at index 6 and score equal to totalScore
                if (threeOfKind || fourOfKind || yahtzee) {
                    scoreArray[6] = totalScore;
                    score = totalScore;
                }
                    //Else sets scoreArray at index 6 equal to 0
                else {
                    scoreArray[6] = 0;
                }
                break;
            case FOUR_OF_KIND:
                //If the case is FOUR_OF_KIND, it will check if fourOfKind or yahtzee is true, then it will set scoreArray at index 7 and score equal to totalScore
                if (fourOfKind || yahtzee){
                    scoreArray[7] = totalScore;
                    score = totalScore;
                }
                    //Else sets scoreArray at index 7 equal to 0
                else {
                    scoreArray[7] = 0;
                }
                break;
            case FULL_HOUSE:
                //If the case is FULL_HOUSE, it will check if fullHouse or yahtzee is true, then it will set scoreArray at index 8 and score equal to 25
                if (fullHouse || yahtzee){
                    scoreArray[8] = 25;
                    score = 25;
                }
                    //Else sets scoreArray at index 8 equal to 0
                else {
                    scoreArray[8] = 0;
                }
                break;
            case SMALL_STRAIGHT:
                //If the case is SMALL_STRAIGHT, it will check if smallStraight is true, then it will set scoreArray at index 9 and score equal to 30
                if (smallStraight){
                    scoreArray[9]= 30;
                    score = 30;
                }
                    //Else sets scoreArray at index 9 equal to 0
                else {
                    scoreArray[9] = 0;
                }
                break;
            case LARGE_STRAIGHT:
                //If the case is LARGE_STRAIGHT, it will check if largeStraight is true, then it will set scoreArray at index 10 and score equal to 40
                if (largeStraight){
                    scoreArray[10]=40;
                    score = 40;
                }
                    //Else sets scoreArray at index 9 equal to 0
                else {
                    scoreArray[10] = 0;
                }
                break;
            case CHANCE:
                //Sets scoreArray at index 11 and score equal to totalScore
                scoreArray[11]=totalScore;
                score = totalScore;
                break;
            case YAHTZEE:
                //If the case is YAHTZEE, it will check if yahtzee is true, then it will set scoreArray at index 12 and score equal to 50
                if (yahtzee) {
                    scoreArray[12] = 50;
                    score = 50;
                }
                    //Else sets scoreArray at index 12 equal to 0
                else {
                    scoreArray[12] = 0;
                }
                break;
        }
        return score; //Returns the variable score
    }


    //This function is called calcScore and it returns a score of a hand (5 dice) for given row in the board.
    //Note the rows are indexed from zero.
    //For example if the hand is 2 1 1 5 1 then calcScore(hand, ONES) returns 3 and  calcScore(hand, TWOS) returns 2.
    //Input: pointer called hand of type Hand class and int variable called row
    //Output: int value returned by switchCase function
    int calcScore(Hand *hand, int row) {
        bool hasOne = false;
        bool hasTwo = false;
        bool hasThree = false;
        bool hasFour = false;
        bool hasFive = false;
        bool hasSix = false;
        bool twoOfKind = false;
        bool threeOfKind = false;
        bool fourOfKind = false;
        bool fullHouse = false;
        bool smallStraight = false;
        bool largeStraight = false;
        bool chance;
        bool yahtzee = false;
        int totalScore = 0;
        int score = 0;
        int diceCounter[6] = {0, 0, 0, 0, 0, 0}; //Creates a dice counter array with each index value initialized to 0
       //For loop that goes through the value in HAND_SIZE which is 5
        for (int i = 0; i < HAND_SIZE; i++) {
            int indexDiceArr = hand->getDice(i)->reveal(); //Sets a int value called indexDiceArr equal to a pointer that ultimately points to getDice then reveal
            totalScore += indexDiceArr; //Adds indexDiceArr in totalScore
            diceCounter[indexDiceArr-1]+=1; //Will add 1 to the diceCounter at the index of indexDiceArr minus 1
        }
        //This for loop going through each of the 5 die in the hand
        for (int i =0; i < 5; i++){
            //If the value of the die in the hand is equal to 1, it will set hasOne equal to true
            if (1 == hand->getDice(i)->reveal()) {
                hasOne = true;
            }
            //If the value of the die in the hand is equal to 2, it will set hasTwo equal to true
            if (2 == hand->getDice(i)->reveal()) {
                hasTwo = true;
            }
            //If the value of the die in the hand is equal to 3, it will set hasThree equal to true
            if (3 == hand->getDice(i)->reveal()) {
                hasThree = true;
            }
            //If the value of the die in the hand is equal to 4, it will set hasFour equal to true
            if (4 == hand->getDice(i)->reveal()) {
                hasFour = true;
            }
            //If the value of the die in the hand is equal to 5, it will set hasFive equal to true
            if (5 == hand->getDice(i)->reveal()) {
                hasFive = true;
            }
            //If the value of the die in the hand is equal to 6, it will set hasSix equal to true
            if (6 == hand->getDice(i)->reveal()) {
                    hasSix = true;
            }
        }
        //This for loop will go through 6 times to count how many index values are equal to each other and will set certain boolean variable equal accordingly
        for (int j = 0; j < 6; j++) {
            if (diceCounter[j] == 2) {
                twoOfKind = true;
            } else if (diceCounter[j] == 3) {
                threeOfKind = true;
            } else if (diceCounter[j] == 4) {
                fourOfKind = true;
            } else if (diceCounter[j] == 5) {
                yahtzee = true;
            }
        }
        //If there is a one, two, three, and four in the hand, then it will set smallStraight equal to true
        if (hasOne && hasTwo && hasThree && hasFour) {
            smallStraight = true;
        }
        //If there is a two, three, four,and five in the hand, then it will set smallStraight equal to true
        if (hasTwo && hasThree && hasFour && hasFive) {
            smallStraight = true;
        }
        //If there is a three, four, five, and six in the hand, then it will set smallStraight equal to true
        if (hasThree && hasFour && hasFive && hasSix) {
            smallStraight = true;
        }
        //If there is a one, two, three, four, and five in the hand, then it will set largeStraight equal to true
        if (hasOne && hasTwo && hasThree && hasFour && hasFive) {
            largeStraight = true;
        }
        //If there is a two, three, four, five, and six in the hand, then it will set largeStraight equal to true
        if (hasTwo && hasThree && hasFour && hasFive && hasSix) {
            largeStraight = true;
        }
        //If threeOfKind and twoOfKind are equal to true, then it will set fullHouse equal to true
        if (threeOfKind && twoOfKind) {
            fullHouse = true;
        }
        return switchCase(row,diceCounter,score,totalScore, threeOfKind, fourOfKind,fullHouse,smallStraight,largeStraight,yahtzee);
    }


    //This function displays the board and will show a dash if the scoreArray at a certain index is equal to -1, otherwise, it will display number value
    //Input: none
    //Output: displays the board
    void show() {
        string dash = "-";
        if (scoreArray[0] == -1) {
            cout << "1.   Ones:                        " << dash << endl;
        }
        else{
            cout << "1.   Ones:                        " << scoreArray[0] << endl;
        }

        if (scoreArray[1] == -1) {
            cout << "2.   Twos:                        " << dash << endl;
        }
        else{
            cout << "2.   Twos:                        " << scoreArray[1] << endl;
        }

        if (scoreArray[2] == -1) {
            cout << "3.   Threes:                      " << dash << endl;
        }
        else{
            cout << "3.   Threes:                      " << scoreArray[2] << endl;
        }

        if (scoreArray[3] == -1) {
            cout << "4.   Fours:                       " << dash << endl;
        }
        else{
            cout << "4.   Fours:                       " << scoreArray[3] << endl;
        }

        if (scoreArray[4] == -1) {
            cout << "5.   Fives:                       " << dash << endl;
        }
        else{
            cout << "5.   Fives:                       " << scoreArray[4] << endl;
        }

        if (scoreArray[5] == -1) {
            cout << "6.   Sixes:                       " << dash << endl;
        }
        else{
            cout << "6.   Sixes:                       " << scoreArray[5] << endl;
        }

        cout << "     Sum:                         " << getUpperScore() << endl; //Displays the output of the function getUpperScore
        cout << "     Bonus:                       " << getBonusScore() << endl; //Displays the output of the function getBonusScore

        if (scoreArray[6] == -1) {
            cout << "7.   Three of a kind:             " << dash << endl;
        }
        else{
            cout << "7.   Three of a kind:             " << scoreArray[6] << endl;
        }

        if (scoreArray[7] == -1) {
            cout << "8.   Four of a kind:              " << dash << endl;
        }
        else{
            cout << "8.   Four of a kind:              " << scoreArray[7] << endl;
        }

        if (scoreArray[8] == -1) {
            cout << "9.   Full House:                  " << dash << endl;
        }
        else{
            cout << "9.   Full house:                  " << scoreArray[8] << endl;
        }

        if (scoreArray[9] == -1) {
            cout << "10.  Small straight:              " << dash << endl;
        }
        else{
            cout << "10.  Small straight:              " << scoreArray[9] << endl;
        }

        if (scoreArray[10] == -1) {
            cout << "11.  Large straight:              " << dash << endl;
        }
        else{
            cout << "11.  Large straight:              " << scoreArray[10] << endl;
        }

        if (scoreArray[11] == -1) {
            cout << "12.  Chance:                      " << dash << endl;
        }
        else{
            cout << "12.  Chance:                      " << scoreArray[11] << endl;
        }

        if (scoreArray[12] == -1) {
            cout << "13.  Yahtzee:                     " << dash << endl;
        }
        else{
            cout << "13.  Yahtzee:                     " << scoreArray[12] << endl;
        }

        cout << "Total:                            " << getTotalScore() << endl;
    }


    //This function returns the score of the upper part of the board
    //Input: none
    //Output: int variable called upperTotalScore
    int getUpperScore(){
        int upperTotalScore = 0;
        //This for loop goes through the loop six times and starts at index ONES
        for (int i = ONES; i < 6; ++i){
            //This if statement checks if the value at scoreArray index is not equal to -1, then it will add the value to upperTotalScore
            if (scoreArray[i] != -1){
                upperTotalScore+=scoreArray[i];
            }
        }
        return upperTotalScore; //Returns the int variable called upperTotalScore
    }


    //This function returns the score of the lower part of the board
    //Input: none
    //Output: int variable called lowerTotalScore
    int getLowerScore() {
        int lowerTotalScore = 0;
        //This for loop goes through the loop until the value in YAHTZEE and starts at index THREE_OF_KIND
        for (int i = THREE_OF_KIND; i < YAHTZEE; ++i){
            //This if statement checks if the value at scoreArray index is not equal to -1, then it will add the value to lowerTotalScore
            if (scoreArray[i] != -1){
                lowerTotalScore+=scoreArray[i];
            }
        }
        return lowerTotalScore;//Returns the int variable called upperTotalScore
    }


    //This function will check if the value returned in the getUpperScore function is greater than 63.
    //If it is greater than 63, it will return 35 bonus points, otherwise it will return 0.
    //Input: none
    //Output: 35 or 0
    int getBonusScore(){
        if (getUpperScore()>=63){
            return 35;
        }
        else{
            return 0;
        }
    }


    //This function will return the total score by adding the values in getUpperScore, getLowerScore, and getBonusScore
    //Input: none
    //Output: int variable called completeScore
    int getTotalScore(){
        int completeScore = 0;
        completeScore = getUpperScore()+getLowerScore()+getBonusScore();
        return completeScore;
    }


    //This function will play a hand based on the selected row
    //Input: pointer called hand of type Hand class and int variable called row
    //Output: none
    void play(Hand *hand, int row){
        //This if statement will send values to the calcScore function as long as the isPlayed function and isFinished does not equal true
        if (isPlayed(row)!= true){
            if (isFinished() != true) {
                calcScore(hand, row);
            }
        }
    }


    //This function check to see if a row has been played or not by looking if the value in scoreArray at row value is not equal to -1 (returns true if a row has been played)
    //Input: int variable called row
    //Output: boolean variable called isDonePlaying
    bool isPlayed(int row){
        bool isDonePlaying = false;
        if (scoreArray[row]!= -1){
            isDonePlaying = true;
        }
        return isDonePlaying;
    }


    //This function checks to see if all rows haven been played or not using a for loop that goes through the value in BOARD_SIZE and makes sure isDone is equal to true.
    //Then it returns true if all rows have been played
    //Input: none
    //Output: boolean variable called isDone
    bool isFinished() {
        bool isDone = true;
        for (int i=0; i < BOARD_SIZE && isDone; i++){
            isDone=isDone && isPlayed(i);
        }
        return isDone;
    }

private:
    int scoreArray[13]={-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}; //Sets each value in the scoreArray equal to -1
};

//#######################################################################################

//The run function is the main loop of your program and calls functions in other classes
//Input: none
//Output: output statements and values
void run() {

    Game player; //Creates an instance of Game called player
    Hand *handOne = new Hand(); //Initializes a pointer called handONe of type Hand class and sets it to a new Hand()

    //This while loop will run as long is the value returned in isFinished is not equal to true
    while (!player.isFinished()){
        player.show(); //Displays the board of the player object
        int rollCounter =0;//Initializes an int variable called rollCounter equal to 0
        string userInput; //Creates a string variable called userInput

        handOne->play(); //Points to the function called play in Hand class
        rollCounter++; //Increases the rollCounter by one
        cout << "Hand: ";
        handOne->show(); //Points to the function called show in Hand class

        //This while loop will run as long as the rollCounter is less than 3
        while (rollCounter < 3){
            cout << "Keep Dice (s to stop rolling): " << endl;
            cin >> userInput; //Gets the user's input and stores it into userInput

            //If the user inputs "s", then the loop will break
            if (userInput =="s"){
                break;
            }
            //This else statement will point to the setSelection function in the Hand class and sends userInput to the parameter and will point to the play function in the Hand class
            else {
                handOne->setSelection(userInput);
                handOne->play();
                rollCounter++; //Increases the rollCounter by one
            }
            cout << "Hand: ";
            handOne->show(); //Points to the function called show in Hand class

        }
        int rowInput;
        cout << "Select a combination to play: " << endl;
        cin>> rowInput; //Gets the user's input and stores it into rowInput

        //This while loop will run as long the player instance isPlayed function is true; also rowInput minus one is passed to the isPlayed function
        while (player.isPlayed(rowInput-1)){
            cout << "This combination has been played. Select another one: " << endl;
            cin >> rowInput; //Gets the user's input and stores it into rowInput
        }
        player.play(handOne,rowInput-1); //Calls the play function in the Game class and passes handOne and rowInput minus one
    }
}

//void test_case() {
//    Game game;
//    Hand* hand = new Hand();
//
//
//    bool check1 = true;
//    cout << "score for small straight: " << game.calcScore(hand, SMALL_STRAIGHT) << endl;
//    if (game.calcScore(hand, SMALL_STRAIGHT) != 30) {
//        check1 = false;
//    }
//    if (check1) {
//        cout << "check 1 passed\n";
//    }
//
//    hand->getDice(0)->setValue(2);
//    hand->getDice(1)->setValue(2);
//    hand->getDice(2)->setValue(2);
//    hand->getDice(3)->setValue(2);
//    hand->getDice(4)->setValue(2);
//
//    bool check2 = true;
//    cout << game.calcScore(hand, YAHTZEE);
//    if (game.calcScore(hand, YAHTZEE) != 50) {
//        check2 = false;
//    }
//
//    if (check2) {
//        cout << "check 2 passed\n";
//    }
//
//    hand->getDice(0)->setValue(3);
//    hand->getDice(1)->setValue(2);
//    hand->getDice(2)->setValue(5);
//    hand->getDice(3)->setValue(6);
//    hand->getDice(4)->setValue(3);
//
//    bool check3 = true;
//    if (game.calcScore(hand, LARGE_STRAIGHT) != 0) {
//        check3 = false;
//    }
//
//    if (check3) {
//        cout << "check 3 passed\n";
//    }
//
//    hand->getDice(0)->setValue(1);
//    hand->getDice(1)->setValue(2);
//    hand->getDice(2)->setValue(3);
//    hand->getDice(3)->setValue(4);
//    hand->getDice(4)->setValue(6);
//
//    bool check4 = true;
//    if (game.calcScore(hand, LARGE_STRAIGHT) != 0) {
//        check4 = false;
//    }
//
//    if (check4) {
//        cout << "check 4 passed\n";
//    }
//
//}

// THE AUTOGRADER WILL REPLACE THE MAIN FUNCTION. 
// DO NOT ADD ANY LOGIC OF YOUR PROGRAM HERE.
int main() {

    srand(time(0));
    run();
    //test_case();
    return 0;
}