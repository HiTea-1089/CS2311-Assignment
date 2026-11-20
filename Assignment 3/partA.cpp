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

// color is an pointer to color array, while num is an pointer to number array
void initSequence(Card* cardSeq, char colorName[][10], int* color, int* num);
void printSequence(Card* cardSeq);
int main() {
	char colorName[4][10] = {"Red", "Yellow", "Blue", "Green"};
	Card cardSeq[6];
	int color[6];
	int num[6];
	int seed;
	cout << "Enter the seed for random number generation: ";
	cin >> seed;
	// Table 1 hardcoded sequences. color value: Red=1 Yellow=2 Blue=3 Green=4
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
	initSequence(cardSeq, colorName, color, num);
	printSequence(cardSeq);
	return 0;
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
