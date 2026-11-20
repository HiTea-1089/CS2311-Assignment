#include<iostream>
#include<cstring>
using namespace std;
class Card
{
public:
	Card();
	void setColor(char* n);
	void setValue(int v);
	void setNum(int num);
	char* getColor();
	int getVal();
	int getNum();
private:
	char* color;
	int value;
	int number;
};

Card::Card() {
	color = new char[10];
	color[0] = '\0';
	value = 0;
	number = 0;
}
void Card::setColor(char* n) {
	if (n == 0) {
		color[0] = '\0';
		return;
	}
	strcpy(color, n);
}
void Card::setValue(int v) {
	value = v;
}
void Card::setNum(int num) {
	number = num;
}
char* Card::getColor() {
	return color;
}
int Card::getVal() {
	return value;
}
int Card::getNum() {
	return number;
}

void initSequence(Card* cardSeq, char colorName[][10], int* color, int* num);
void printSequence(Card* cardSeq);
void printRemaining(Card* cardSeq, int* flag);
bool hasSuitable(Card* cardSeq, int* flag, int lastVal, int lastNum);
int countRemaining(int* flag, int n);
void fillFromSeed(int seed, int* color, int* num);
int main() {
	char colorName[4][10] = {"Red", "Yellow", "Blue", "Green"};
	Card cardSeq[6];
	int color[6];
	int num[6];
	int seed;
	cout << "Enter the seed for random number generation: ";
	cin >> seed;
	fillFromSeed(seed, color, num);
	initSequence(cardSeq, colorName, color, num);
	cout << "Your card sequence: ";
	printSequence(cardSeq);

	Card ComcardSeq[6];
	int colorc[6] = {1, 4, 4, 2, 4, 3};
	int numc[6] = {1, 9, 4, 3, 3, 5};
	initSequence(ComcardSeq, colorName, colorc, numc);
	cout << "Computer's card sequence: ";
	printSequence(ComcardSeq);

	int flagP[6] = {0, 0, 0, 0, 0, 0};
	int flagC[6] = {0, 0, 0, 0, 0, 0};
	// computer plays first card
	flagC[0] = 1;
	int lastVal = ComcardSeq[0].getVal();
	int lastNum = ComcardSeq[0].getNum();
	cout << "The computer plays " << ComcardSeq[0].getColor() << ComcardSeq[0].getNum()
	     << ", please input two integers to represent the card you plan to play: ";
	int pv, pn;
	while (cin >> pv >> pn) {
		bool suitableExists = hasSuitable(cardSeq, flagP, lastVal, lastNum);
		if (!suitableExists) {
			// must input 0 0, otherwise also lose; result is lose either way
			cout << "Game ends. you lose" << endl;
			return 0;
		}
		// there is at least one suitable card, input must be one of them
		bool valid = false;
		int foundIdx = -1;
		if (pv >= 1 && pv <= 4 && pn >= 1 && pn <= 9) {
			if (pv == lastVal || pn == lastNum) {
				for (int i = 0; i < 6; i++) {
					if (flagP[i] == 0 && cardSeq[i].getVal() == pv && cardSeq[i].getNum() == pn) {
						valid = true;
						foundIdx = i;
						break;
					}
				}
			}
		}
		if (!valid) {
			cout << "Game ends. you lose" << endl;
			return 0;
		}
		// play the card
		flagP[foundIdx] = 1;
		lastVal = pv;
		lastNum = pn;
		int remP = countRemaining(flagP, 6);
		int remC = countRemaining(flagC, 6);
		if (remP == 0 && remC == 0) {
			cout << "Game ends. A draw" << endl;
			return 0;
		}
		// check whether computer has suitable card
		if (!hasSuitable(ComcardSeq, flagC, lastVal, lastNum)) {
			cout << "Game ends. You win" << endl;
			return 0;
		}
		cout << "Game continues. Your remaining card(s): ";
		printRemaining(cardSeq, flagP);
		// computer plays first suitable card
		int cIdx = -1;
		for (int i = 0; i < 6; i++) {
			if (flagC[i] == 0 && (ComcardSeq[i].getVal() == lastVal || ComcardSeq[i].getNum() == lastNum)) {
				cIdx = i;
				break;
			}
		}
		flagC[cIdx] = 1;
		lastVal = ComcardSeq[cIdx].getVal();
		lastNum = ComcardSeq[cIdx].getNum();
		remP = countRemaining(flagP, 6);
		remC = countRemaining(flagC, 6);
		if (remP == 0 && remC == 0) {
			cout << "Game ends. A draw" << endl;
			return 0;
		}
		cout << "The computer plays " << ComcardSeq[cIdx].getColor() << ComcardSeq[cIdx].getNum()
		     << ", please input two integers to represent the card you plan to play: ";
	}
	// input ended unexpectedly -> lose
	cout << "Game ends. you lose" << endl;
	return 0;
}

void fillFromSeed(int seed, int* color, int* num) {
	static int colorTable[21][6] = {
		{0,0,0,0,0,0},
		{2,3,2,3,3,2},
		{2,3,1,3,2,2},
		{1,3,4,3,2,2},
		{4,4,2,4,1,2},
		{3,4,1,4,1,3},
		{3,4,3,1,1,3},
		{2,4,2,1,4,3},
		{1,4,4,2,4,3},
		{1,4,3,2,3,3},
		{4,1,2,3,3,3},
		{3,1,4,3,3,3},
		{2,1,3,4,2,3},
		{2,1,1,4,2,3},
		{1,1,4,4,1,3},
		{4,1,2,1,1,4},
		{3,2,1,1,4,4},
		{3,2,4,2,4,4},
		{2,2,2,2,4,4},
		{1,2,1,3,3,4},
		{4,2,3,3,3,4}
	};
	static int numTable[21][6] = {
		{0,0,0,0,0,0},
		{9,5,2,1,3,3},
		{3,3,4,8,2,2},
		{6,2,7,5,1,1},
		{9,9,1,3,9,9},
		{2,6,3,1,7,8},
		{5,5,7,8,6,7},
		{8,3,1,5,5,6},
		{1,9,4,3,3,5},
		{5,7,6,1,2,4},
		{7,6,9,7,1,3},
		{1,4,3,5,8,2},
		{4,1,6,2,7,1},
		{6,9,8,9,6,9},
		{9,7,3,6,5,8},
		{3,5,6,4,4,7},
		{6,3,9,2,2,6},
		{8,1,2,9,1,5},
		{2,8,5,6,9,4},
		{5,7,8,4,8,3},
		{7,4,1,2,7,2}
	};
	if (seed >= 1 && seed <= 20) {
		for (int i = 0; i < 6; i++) {
			color[i] = colorTable[seed][i];
			num[i] = numTable[seed][i];
		}
	} else {
		for (int i = 0; i < 6; i++) {
			color[i] = 1;
			num[i] = 1;
		}
	}
}

void initSequence(Card* cardSeq, char colorName[][10], int* color, int* num) {
	for (int i = 0; i < 6; i++) {
		cardSeq[i].setValue(color[i]);
		cardSeq[i].setColor(colorName[color[i] - 1]);
		cardSeq[i].setNum(num[i]);
	}
}

void printSequence(Card* cardSeq) {
	for (int i = 0; i < 6; i++) {
		if (i > 0) cout << " ";
		cout << cardSeq[i].getColor() << cardSeq[i].getNum();
	}
	cout << endl;
}

void printRemaining(Card* cardSeq, int* flag) {
	bool first = true;
	for (int i = 0; i < 6; i++) {
		if (flag[i] == 0) {
			if (!first) cout << " ";
			cout << cardSeq[i].getColor() << cardSeq[i].getNum();
			first = false;
		}
	}
	cout << endl;
}

bool hasSuitable(Card* cardSeq, int* flag, int lastVal, int lastNum) {
	for (int i = 0; i < 6; i++) {
		if (flag[i] == 0 && (cardSeq[i].getVal() == lastVal || cardSeq[i].getNum() == lastNum)) {
			return true;
		}
	}
	return false;
}

int countRemaining(int* flag, int n) {
	int c = 0;
	for (int i = 0; i < n; i++) if (flag[i] == 0) c++;
	return c;
}
