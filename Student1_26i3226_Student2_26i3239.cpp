//Mubeen Ahmed 26i-3226
//Huda Talal 26i-3239
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
#include<fstream>
#include<windows.h>
#include<string>
using namespace std;

const int PLAYERS = 2; // the game always has 2 players
const int DECK_SIZE = 52; // cards in one deck
const int START_CARDS = 7; // cards dealt to each player
const int MAX_HAND = 52; // the most cards one hand can hold
const int LIMIT = 502; // 502 or more loses the game
const int MAX_SCORES = 10; // records kept in highscores.txt
const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3; // suits
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10; // values
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19; // special cards
const int NO_DEMAND = -1; // no Jack demand is waiting
const int DRAW = 0; // 0 = draw / accept a penalty or skip
// Console colours (same numbers as the Card Printing example)
const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;

// creating Deck function: Mubeen
void  createDeck(int deck[], int &deckSize){
	for(int i=0; i<52; i++){ // adding cards in the deck
		deck[i] =i;
	}
	deckSize = DECK_SIZE; //deckSize is equal to DECK_SIZE

}
//Shuffling deck function : Mubeen
void shuffleDeck(int deck[], int deckSize){
	     
	    int copy[deckSize];
	    for(int i=0; i < deckSize; i++){ // making copy of Deck because we'll be using it to shuffle the dock
	    	copy[i] = deck[i];
		}
        for(int i=deckSize -1; i>=0; i--){
        bool sahi = true; //this bool is for to check whether the card is already exist
		int patto = copy[rand()% deckSize]; //stroing random card in patto
		 for(int j=i+1; j< deckSize ; j++){
		 	if(patto == deck[j]){ //this condition checks whether the card already exist or not
		 		sahi = false; //if Yes the set sahi = false 
			 }
		 }
				if(sahi == true){
				//this block will onyl execute when sahi is true which only will be true when card is unique
		     	deck[i] = patto;
	                         	}
	        	else{
		           	i++; //increament in i means the loop will run one more time because the card already exist
	            	} 
		}
	
	
		}
	
//Drwaing card Function : Mubeen 
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize){
     if(deckSize == 0){
     	if(discardSize <= 1){
     		//this block check that whether discardSize is <=1
     		return -1;
		 }
		 else{
		 	int top = discardPile[discardSize - 1]; //top will store the top card because in the discard pile the last element is the top card that's why we used discardSize -1
		 	int size = 0;
		 	for(int i=0; i< discardSize - 1; i++){
		 		deck[size] = discardPile[i]; //Since the deck is empty so we are moving cards from discardPile to deck from where we are drawing the cards
		 		size++;
			 }
			deckSize = size; //updating deckSize
			discardSize = 1; //updating discardSize equal to 1 because only top card is left in discardPile
			discardPile[0] = top; //it means k disracdPile me sif ek hi card hy that's we are placing it one 0th index
			shuffleDeck(deck,deckSize); //finally calling shuffle deck adter filling the deck
		
		 }
	 }
	   //Following block will excute only when deck isn't empty
	 	int tash = deck[deckSize -1]; //storing top card in 
			deckSize--; // decreasing deck size
			return tash; //after all shukr alhumdulilah finally retruning the card jo abhi draw hua hy
}


//Illegl card checking funtion : Mubeen
bool isLegalCard(int card, int topCard, int demandSuit,int pendingDraw, bool pendingSkip){ //card contain a number, topcard contain top card, demandsuit is the card type which is required, pending draw check the number of cards as penalty and pending skip check the wether the card is 8 or not
                /*Yahan pr condition ka flow carefully dekhna hy 
				Q k agr wo thora uper neechy hogaya to phir masla hojaye ga in summ: 
				pehly penality then pending skip then demand suit and in the end me top val wali condtion */
				
				 int suit = card/13; //sotres the suit number
                 int val = card % 13; // store the card value
                 int topsuit = topCard/13; //store the top card's type
                 int topval = topCard%13; //store the top card's value
                 bool type=false; //store the wether card is legal or not
                 //following block will run jb cards pending draw me hongy
				 if(pendingDraw > 0){
				 	
				 	if(topval == TWO){ //means if one player plays 2 and then they should counter with only 2
				 		if(val == TWO)
				 		type= true;
				 		else
				 		type= false;
					 }
					 else if(topval == ACE){//means if one player plays ACE and then they should counter with only ACE
					 	if(val == ACE)
					 	type= true;
				 		else
				 		type= false;
					 }
				 }	
				 //this is block is for card no:8 which is responsible for skip
				 else if(pendingSkip == true){
				 	if(val == EIGHT) //this checks that if the have eight in their hand thay can play otherwise all others cards are illeagal
				     	type= true;
				 		else
				 		type= false;
				 }
				 //if player play Jack of anysuit or plays a card of 7 hearts they will be leagal always
				 else if(val == JACK|| card == SEVEN_OF_HEARTS){
				 	type = true;
				 }
				 //following block chechks that if there is any demand suit then the player must play the demanded suit all others suits are illegal
				 else if(demandSuit != NO_DEMAND){
				 	 	if(suit == demandSuit){
				 	     	type =  true;
					 }
					 else{
					 type = false;
					 }
				 }
				 else{
				 	if(suit == topsuit || topval == val){ //if you match the top cards suit or value than that card is leagal else it is illeagal
				 		type = true;
					 }
					 else{
					 	type =  false;
					 }
				 }
				 
				return type; // FINALLY returning our decision after checking all above condtions
				 }
				 
// Apply Effect function : Mubeen 
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit){
	 demandSuit = NO_DEMAND; //Intially assigning it as there isn't any demand
	 int val = card%13; //checking value
	 if(val == TWO){
	 	//agr value 2 hui to 2 cards draw knry ki panelty
	 	pendingDraw += 2;
	 }
	 else if(card == ACE_OF_SPADES){
	 	//agr card Ace of spades  hua to 5 cards draw knry ki panelty but is bachny ky liye counter me ACE chlna pary ga
	 	pendingDraw = 5;
	 }
	 else if(val == EIGHT){
	 	//agr eight play hua to agla player skip but agr samny waly bandy ky pass 8 hua to then wo chl sakta hy
	 	pendingSkip = true;
	 }
	 else if(val == JACK){
	 	//jab hum Jack chaly gy to hamrai choicee hogi ham jo demand rakhy
	 	demandSuit = chosenSuit;
	 }
	 
}

//Get card points Functions : Mubeen
int getCardPoints(int card){
	int val = card % 13; //stores value
	int point=0;
	 if(card == ACE_OF_SPADES || card == SEVEN_OF_HEARTS){
	 	point = 100; //if after loosing you have these cards your penalty will be 100
	 
	 }
	 else if(val == TWO || val == EIGHT || val == JACK){
	 	point = 30;//if after loosing you have these cards your penalty will be 30
	 }
	 else if(val == ACE){
	 	point = 20;//if after loosing you have these cards your penalty will be 20
	 }
	 else if(val == 9 || val == 12 || val == 11){
	 	point = 10; //if after loosing you have these cards your penalty will be 10
	 }
	 else if( card != SEVEN_OF_HEARTS){
	 	point = 5; //if after loosing you have these cards your penalty will be 10
	 }
	 	return point;
}
	 
// next function is Choice of Computer in choosing SUit : Mubeen	 
int chooseComputerSuit(int hand[], int handSize){
	/*sab sy pehly ye loop chalaye ga or pury hand me sy check kry ga
	kitny spades hy kitny hearts hy kitny diomands and kitny club hy
	then hm usko array me store kry gy then uss array me maximum find
	kry gy phir uss max ka index return kry gy*/
	
int spades = 0, hearts = 0, dimnds = 0,club = 0;
for(int i=0; i<handSize; i++){ // this one will count the occurance of suits
	int m = hand[i]/13;
	if(m == 0)
	   spades++;
	else if(m == 1)
	  hearts++;
	else if (m== 2)
	  dimnds++;
	else if(m==3)
	  club++;
	  
}
int arr[4] = {spades,hearts,dimnds,club};
int max = arr[0],idx=0;
//following code will find the which is most occured suit
for(int i=1; i<4; i++){
	if(arr[i] > max){
		max = arr[i];
		idx = i;
	}
}
return idx; // finally retruning idx of 
	
}

//Function: it will decide which card computer will choose : Mubeen
int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip){
	int z=0, arr[MAX_HAND], j=0; // z means no: of leagal cards and in array we will store the position of legal card and j tracks next available index in arr[
	int n=0, best=0; // n store the position of currenly selected best card snd best card store the highest point found.. 
	for(int i=0; i<handSize; i++){
		int card = hand[i];
		bool check = isLegalCard(card,topCard,demandSuit,pendingDraw,pendingSkip);
		// if card is legal then it wil be added to arr[] through following if block
	  if(check == true){
	  	arr[j] = i + 1;
	  	j++;
	  	z++;
	  }
	}
	//this loop will decide which card should we play from the lagal cards by comapring points 
	for(int i=0; i<z; i++){
		int card = hand[arr[i] - 1];
		if(card == SEVEN_OF_HEARTS){ // if legal card is 7 of Hearts then it will be 
			return arr[i];
		}
		int points = getCardPoints(card); // the card with heighest point will be played
		if(points > best){
			best = points;
			n = arr[i];
		}
	}
	return n;
}


/*  **FOLLOWING FUNCTION ARE WRITTEN BY MY TEAMMATE HUDA** */

//Following are the function written by Huda 

//this part is taken from the helper code uploaded on GCR:

// Set the console text and background colors using Windows color numbers 0-15.
void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
}
// Clear the console window using the Windows CLS command.
void clearScreen() {
    system("CLS");
}
// Each card is an integer from 0 to 51: suit * 13 + value.
int getSuit(int card) {
    return card / 13;
}

// Values run from 0 (Ace) to 12 (King); 9 represents a 10.
int getValue(int card) {
    return card % 13;
}

//HELPER CODE BLOCK END

void printColored(const string text, int fg, int bg = BLACK) {
    setColor(fg, bg);
    cout << text;
    setColor(WHITE, BLACK);
}

int readChoice(int low, int high){
    int number;
    while(true){
    cout << "Enter your choice ("<< low<< "-"<< high<< "): ";
    if (cin>>number){
        if(number < low || number > high){
            setColor(LIGHT_RED, BLACK);
            cout << "Please enter a number from " << low << " to " << high << ": ";
            setColor(WHITE, BLACK);} 
		else{
            return number;}} //input validation 
	else{
        setColor(LIGHT_RED,BLACK);
        cout << "Please enter a number from " << low << " to " << high << ": ";
        setColor(WHITE,BLACK);
        cin.clear(); //used to reset the screen after invalid input error
        cin.ignore(1000,'\n');}}} // used to ignore or clear unwanted caracters so they won't interfere with cin


//MAIN MENU
void showInstructions(){
    clearScreen();
    setColor(WHITE, BLACK);

    cout << "--------------------------------------------------" << endl;
    printColored("                   INSTRUCTIONS                   ", LIGHT_RED);
    cout << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "1. Each player gets "; 
	printColored("7", LIGHT_RED); 
	cout << " cards. Empty your hand to win."<<endl;
    cout << "2. Match the top card by suit or value, or press "; 
	printColored("0", LIGHT_RED); 
	cout << " to draw." << endl;
    cout << "3. "; 
	printColored("J", LIGHT_RED); 
	cout << " : play on any card and choose the next suit."<<endl;
    cout << "4. "; 
	printColored("2",LIGHT_RED); 
	cout << " : next player draws "; 
	printColored("2",LIGHT_RED); 
	cout << " (answer with a 2)." << endl;
    cout << "5. "; 
	printColored("A\x06",LIGHT_RED); 
	cout << " : next player draws "; 
	printColored("5",LIGHT_RED); 
	cout << " (answer with any Ace)." << endl;
    cout << "6. "; 
	printColored("8",LIGHT_RED); 
	cout << " : next player is skipped (answer with an 8)." << endl;
    cout << "7. "; 
	printColored("7\x03",LIGHT_RED); //\x03 is value for the cards symbols 
	cout << " : play it and you win the round at once!" << endl;
    cout << "8. Cards left in your hand are added to your total." << endl;
    cout << "9. Reach "; 
	printColored("502",LIGHT_RED); 
	cout <<" points and you lose the game."<< endl;
    cout << endl;
    cout << "(Press Enter to return to the Main Menu...)" << endl;
    cin.ignore(1000, '\n');
    cin.get();// used to read single character from input, it won't skip spaces unlike cin>>
}
//MAIN MENU END


//PLAYER'S CHOICES

int colorChoiceToCode(int choice){
    if(choice == 1)
return BLUE;
    if(choice == 2)
return CYAN;
    if(choice == 3)
return MAGENTA;
    return YELLOW;
} // choose colour

string colorChoiceToName(int choice){
    if(choice == 1)
return "Blue";
    if(choice == 2)
return "Cyan";
    if(choice == 3)
return "Magenta";
    return "Yellow";
} 

//agar colour is taken tou error otherwise normal

bool isColorTaken(int colorCode, int colors[], int countSoFar){
    for (int i = 0; i < countSoFar; i++){
    if (colors[i] == colorCode){
    return true;}}
    return false;} //both players cannot pick same colour 

//who do you want to play with: human ya computer

void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer){
	int humanPlayers;
    if (vsComputer){
    humanPlayers=1;} 
	else{
    humanPlayers=PLAYERS;}

    for(int i = 0; i < PLAYERS; i++){
    isComputer[i] = false;}

    for (int i = 0; i < humanPlayers; i++){
    string name;
   
    while(true){
        cout<<"Enter name for Player "<<(i + 1)<<" (one word): ";
        cin>>name;
       //entering name of players 
       
//agar name is taken tou error otherwise normal

bool duplicateName = false;
for(int j = 0; j < i; j++){
    if (names[j] == name){
    duplicateName = true;
    break;}} //players cannot have same names 

if(duplicateName){
    setColor(LIGHT_RED,BLACK);
    cout << "That name is already taken. Enter a different name: ";
    setColor(WHITE,BLACK);} //error message 
   
else{
    names[i] = name;
    break;}}

while(true){
cout << "Choose a colour for " << names[i] << ":" << endl;
for (int a = 1; a <= 4; a++) {
    int code = colorChoiceToCode(a);
    cout << a << ". ";
    if (isColorTaken(code, colors, i)) {
        printColored(colorChoiceToName(a) + " (taken)", GREY);
    } else {
        printColored(colorChoiceToName(a), code);
    }
    cout << endl;
}

    cin.ignore(1000, '\n');
    int choice = readChoice(1, 4);
    int chosenCode = colorChoiceToCode(choice);
    if (isColorTaken(chosenCode, colors, i)) {
        printColored("That colour is already taken. Choose another (1-4): ", LIGHT_RED);}
	else{
    colors[i] = chosenCode;
    break;}}
    }

    if(vsComputer){
    names[1] = "Computer";
    isComputer[1] = true;

    int choices[4] = {BLUE, CYAN, MAGENTA, YELLOW};
    for (int i = 0; i < 4; i++) {
        if (choices[i] != colors[0]) {
        colors[1] = choices[i];
        break;}}
    }

    cout << "Players ready: ";
    printColored(names[0], colors[0]);
    cout << " vs ";
    printColored(names[1], colors[1]);
    cout << ". Press Enter to deal..." << endl;

    cin.ignore(1000, '\n');
    string pauseLine;
    getline(cin, pauseLine);
}

// converting cards values
//Huda
string rankToString(int value){
    if (value == ACE) 
	return "A";
    if (value == TWO) 
	return "2";
    if (value == 2) 
	return "3";
    if (value == 3) 
	return "4";
    if (value == 4) 
	return "5";
    if (value == 5) 
	return "6";
    if (value == SEVEN) 
	return "7";
    if (value == EIGHT) 
	return "8";
    if (value == 8) 
	return "9";
    if (value == 9) 
	return "10";
    if (value == JACK) 
	return "J";
    if (value == 11) 
	return "Q";
	
    return "K";
}

// Converting suit (0-3) to symbols
//Huda
string suitToSymbol(int suit){
	if(suit == SPADES)
        return "\xE2\x99\xA0";  // Spades
    if(suit == HEARTS)
        return "\xE2\x99\xA5";  // Hearts
    if(suit == DIAMONDS)
        return "\xE2\x99\xA6";  // Diamonds
    return "\xE2\x99\xA3"; // Clubs
}

// Converting suit (0-3) to full name for Jack demand messages
//Huda
string suitToName(int suit){
    if (suit == SPADES) 
	return "SPADES";
    if (suit == HEARTS) 
	return "HEARTS";
    if (suit == DIAMONDS) 
	return "DIAMONDS";
    return "CLUBS";}

//Print one horizontal row of cards
//Huda
void printCardRow(const int cards[], int startidx, int endidx, const bool legal[]){
    // 1. Top border
    for (int i = startidx; i < endidx; i++) {
        int borderColor = legal[i] ? LIGHT_GREEN : GREY; //if card is leagal: green otherwise grey
        setColor(borderColor, BLACK);
        cout << "+-----+ ";
    }
    setColor(WHITE, BLACK);
    cout << endl;

    // 2. Middle row with suit shape beside rank
    for (int i = startidx; i < endidx; i++) {
        int borderColor = legal[i] ? LIGHT_GREEN : GREY; //if card is leagal: green otherwise grey
        int suit = getSuit(cards[i]);
        string rank = rankToString(getValue(cards[i])); 
        string shape = suitToSymbol(suit);

        setColor(borderColor, BLACK);
        cout << "| " << rank;
        if (rank != "10") {
            cout << " ";}

        // Hearts and Diamonds are always red
        if (suit == HEARTS || suit == DIAMONDS) {
            setColor(LIGHT_RED, BLACK);} // hearts/dimonds are red
		else{
            setColor(borderColor, BLACK);} 
        cout << shape;

        setColor(borderColor, BLACK);
        cout << " | ";}
        
    setColor(WHITE, BLACK);
    cout << endl;

    // 3. Bottom border
    for (int i = startidx; i < endidx; i++) {
        int borderColor = legal[i] ? LIGHT_GREEN : GREY;
        setColor(borderColor, BLACK);
        cout << "+-----+ ";}
    setColor(WHITE, BLACK);
    cout << endl;

    // 4. Card position numbers
    for (int i = startidx; i < endidx; i++) {
        setColor(WHITE, BLACK);
        int labelNum = i + 1;// cards position from 1 to end 
        if (labelNum < 10) {
            cout << "  [" << labelNum << "]   ";} 
		else{
            cout << " [" << labelNum << "]   ";}}
    cout << endl;
} 
// Show round number, player totals, and card counts
//Huda
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer) {
    setColor(WHITE, BLACK);
    cout << "======================================================" << endl;
    cout << "  502 CARD GAME                         ROUND " << roundNumber << endl;
    cout << "======================================================" << endl;
    cout << "   " << left << setw(16) << "Player"<< right << setw(8) << "Total"<< setw(18) << "Cards in hand" << endl;

    for(int i = 0; i < PLAYERS; i++){
        if (i == currentPlayer){
            cout<<">> ";} 
		else{
            cout<<"   ";}

        setColor(colors[i],BLACK);
        cout<<left<<setw(16)<<names[i];
        setColor(WHITE, BLACK);
        cout<<right<<setw(8)<<totals[i]<< setw(12) << handSize[i] << endl;}
    cout << "------------------------------------------------------" << endl;}

// Show count, top card, and any special card effects
//Huda
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit){
    setColor(WHITE, BLACK);
    cout<<"Draw pile: "<<deckSize<<" cards      Top card:"<<endl;

    int singleCard[1]={topCard};
    bool singleLegal[1]={true};
    printCardRow(singleCard, 0, 1, singleLegal);

    // Waiting effects checked in order
    if(pendingDraw > 0){
        setColor(LIGHT_RED, BLACK);
        if(getValue(topCard) == TWO){
            cout<<"PENALTY: Play a 2 to pass it on, or press 0 to draw " << pendingDraw << " cards." << endl;} 
		else{
            cout<<"PENALTY: Play any Ace to pass it on, or press 0 to draw " << pendingDraw << " cards." << endl;}
        setColor(WHITE, BLACK);}
        // panelties messages for ace and 2 
    if(pendingSkip){
        setColor(YELLOW, BLACK);
        cout << "SKIP: Play an 8 to pass it back, or press 0 to skip your turn." << endl;
        setColor(WHITE, BLACK);}
     // panelties for 8 (skip)
    if (demandSuit != NO_DEMAND){
        setColor(CYAN, BLACK);
        cout << "JACK DEMAND: Play a " << suitToName(demandSuit)<< ", a Jack or 7"; //panelty from jack (changing suit)
        setColor(LIGHT_RED, BLACK);
        cout << suitToSymbol(HEARTS);
        setColor(CYAN, BLACK);
        cout << ", or press 0 to draw." << endl; //no card? draw one by pressing 0
        setColor(WHITE, BLACK);}
    cout<<endl;}

// Print the current player's hand in rows of 10 cards
//Huda
void printHand(int hand[], int handSize, bool legal[]){
    for (int start = 0; start < handSize; start += 10){
        int end = start + 10;
        if (end > handSize){
        end = handSize;}
        printCardRow(hand,start,end,legal);}}

// Read highscores.txt and display up to MAX_SCORES entries (lowest score is best)
//Huda
void showLeaderboard() {
    clearScreen();
    setColor(WHITE, BLACK);

    ifstream inFile("highscores.txt");
    if (!inFile.is_open()) {
        cout << "No scores yet" << endl;
        cout << "\nPress Enter to return to the main menu..." << endl;
        string pauseLine;
        getline(cin, pauseLine);
        return;
    }

    string names[MAX_SCORES];
    int scores[MAX_SCORES];
    int count = 0;

    while (count < MAX_SCORES && inFile >> names[count] >> scores[count]) {
        count++;
    }
    inFile.close();

    if (count == 0) {
        cout << "No scores yet" << endl;
        cout << "\nPress Enter to return to the main menu..." << endl;
        string pauseLine;
        getline(cin, pauseLine);
        return;
    }

    cout << "======================================================" << endl;
    cout << "          LEADERBOARD (lowest total is best)          " << endl;
    cout << "======================================================" << endl;
    cout << left << setw(8) << "Rank"<< setw(20) << "Name"<< right << setw(8) << "Score" << endl;
    cout << left << setw(8) << "   "<< setw(20) << "             "<< right << setw(8) << "      " << endl;
// final scores board 
    for (int i = 0; i < count; i++) {
        cout << left << setw(8) << (i + 1)<< setw(20) << names[i]<< right << setw(8) << scores[i] << endl;}

    cout << "\nPress Enter to return to the main menu..." << endl;
    string pauseLine;
    getline(cin, pauseLine);
}

// Insert a winner's score in ascending order and save up to MAX_SCORES in highscores.txt
//Huda
void saveWinner(string winnerName, int winnerScore) {
    string names[MAX_SCORES + 1];
    int scores[MAX_SCORES + 1];
    int count = 0;

    ifstream inFile("highscores.txt");
    if (inFile.is_open()) {
        while (count<MAX_SCORES && inFile >> names[count] >> scores[count]){
        count++;}
        inFile.close();}

    // Find first position where winnerScore is lower than existing score
    int insertPos = count;
    for (int i = 0; i < count; i++) {
        if (winnerScore < scores[i]) {
        insertPos = i;
        break;}}

    // Shift elements right from insertPos to make room
    for (int i = count; i > insertPos; i--) {
        names[i] = names[i - 1];
        scores[i] = scores[i - 1];}

    // Placing the new winner at insertPos
    names[insertPos] = winnerName;
    scores[insertPos] = winnerScore;
    count++;

    if (count > MAX_SCORES){
        count = MAX_SCORES;}

    ofstream outFile("highscores.txt");
    if (outFile.is_open()){
        for (int i = 0; i < count; i++) {
            outFile << names[i] << " " << scores[i] << endl;}
        outFile.close();}}



int main(){
	 srand(time(0));
     SetConsoleOutputCP(CP_UTF8);  
     int choice;
     string names[PLAYERS];
     int colors[PLAYERS];
     bool isComputer[PLAYERS];
     bool vsComputer;
 do{
	  cout << setw(40) << setfill('=') << "" << endl;
      cout << setfill(' ');
	  cout <<right<< setw(25) << " MAIN MENU " << endl;
      cout << setfill(' ');
      cout << setw(41) << setfill('-') << " " << endl;
      setColor(LIGHT_RED, BLACK);
      cout << "1.";
       setColor(WHITE, BLACK); 
      cout << " Start New Game" << endl;
      setColor(LIGHT_RED, BLACK);
      cout << "2.";   
	  setColor(WHITE, BLACK);  
      cout << " Instructions" << endl;
      setColor(LIGHT_RED, BLACK);
      cout << "3.";
      setColor(WHITE, BLACK);
      cout << " View Leaderboard" << endl;
      setColor(LIGHT_RED, BLACK);
      cout << "4. ";
      setColor(WHITE, BLACK);
      cout << "Exit" << endl;
      cout << setw(41) << setfill('-') << " " << endl;
      cout << endl;

      cout << "Enter your Choice: ";
     choice = readChoice(1,4);
      switch(choice){
      	case 1 :{
      		cout << setfill(' ') << setw(30) << right << "START NEW GAME " << endl;
             cout << setw(50) << setfill('-') << " " << endl;
              int vsCh;
                cout << " 1. Vs Player (2 people share this computer) \n 2. Vs Computer (you against computer)" << endl;
                         	cout << "Enter your Choice(1-2): ";
                            vsCh = readChoice(1,2);
							
                 if(vsCh == 1)
                  vsComputer = false;
                 else if(vsCh == 2)
                  vsComputer = true;
//      		playGame(vsComputer);
      		 break;
		  }
		case 2 :{
			showInstructions();
			break;
		}
		case 3:{
			showLeaderboard();
			break;
		}
		case 4:{
			cout << "Good Bye!!" << endl;
			break;
		}
	  }
		
	}while(choice != 4);
	
	return 0;
}
