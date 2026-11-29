// Representability-even-GH.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#define ZERO 0
#define ONE 1
#define NONZERO 2
#define ANY 3



#include <cstring>
#include <conio.h>
#include <iostream>
#include <time.h>
#include <fstream>


unsigned long long* nTwoton;
char cSize;
char const cSizeMax = 6;
int const nSmallTwoTon[] = { 1,2,4,8,16,32,64 };
int const nSmallThreeTon[] = { 1,3,9,27,81,243,729,2187,6561,19683,59049 };
int const nSmallSixTon[] = { 1,6,36,216,1296,7776,46656,279936,1679616,10077696,60466176 };
int const nSmallSevenTon[] = { 1,7,49,343,2401,16807,117649,823543,5764801,40353607,282475249 };
int const nConnEven[] = { 1,1,1,2,6,22,225 };
char** cSetName;
int cField;
int** nAddInv;
int** nMultInv;

const char cOrder[] = { 0,1,2,4,8,16,32,
						3,5,9,17,33,6,10,18,34,12,20,36,24,40,48,
						7,11,19,35,13,21,37,25,41,49,14,22,38,26,42,50,28,44,52,56,
						15,23,39,27,43,51,29,45,53,57,30,46,54,58,60,31,47,55,59,61,62,63 };


int const nPlus4[][4] = { {0,1,2,3},{1,0,3,2},{2,3,0,1},{3,2,1,0} };
int const nTimes4[][4] = { {0,0,0,0},{0,1,2,3},{0,2,3,1},{0,3,1,2} };

int const nTimes9[][9] = { {0,0,0,0,0,0,0,0,0},
							{0, 1, 2, 3, 4, 5, 6, 7, 8},
							{0, 2, 1, 6, 8, 7, 3, 5, 4},
							{0, 3, 6, 2, 5, 8, 1, 4, 7},
							{0, 4, 8, 5, 6 ,1, 7, 2, 3},
							{0, 5, 7, 8, 1, 3 ,4, 6, 2},
							{ 0, 6, 3, 1, 7, 4, 2, 8, 5 },
							{0, 7, 5, 4, 2, 6, 8, 3, 1},
							{0, 8, 4, 7, 3, 2, 5, 1, 6} };
int const nPlus9[][9] = { {0,1,2,3,4,5,6,7,8},
						  {1,2,0,4,5,3,7,8,6},
						  {2,0,1,5,3,4,8,6,7},
						  {3,4,5,6,7,8,0,1,2},
						  {4,5,3,7,8,6,1,2,0},
						  {5,3,4,8,6,7,2,0,1},
						  {6,7,8,0,1,2,3,4,5},
						  {7,8,6,1,2,0,4,5,3},
						  {8,6,7,2,0,1,5,3,4} };

int const nPlus8[][8] = { {0,1,2,3,4,5,6,7},
						  {1,0,3,2,5,4,7,6},
						  {2,3,0,1,6,7,4,5},
						  {3,2,1,0,7,6,5,4},
						  {4,5,6,7,0,1,2,3},
						  {5,4,7,6,1,0,3,2},
						  {6,7,4,5,2,3,0,1},
						  {7,6,5,4,3,2,1,0} };

int const nTimes8[][8] = { {0,0,0,0,0,0,0,0},
						  {0,1,2,3,4,5,6,7},
						  {0,2,4,6,3,1,7,5},
						  {0,3,6,5,7,4,1,2},
						  {0,4,3,7,6,2,5,1},
						  {0,5,1,4,2,7,3,6},
						  {0,6,7,1,5,3,2,4},
						  {0,7,5,2,1,6,4,3} };

bool bSymmetric;

void deltainttofeasible(unsigned long long nDelta, char* cFeasible);
unsigned long long feasibletoint(char* cFeasible);
void setupindicator();
void printdelta(unsigned long long nDelta);
int determinant(int cMatrix[cSizeMax][cSizeMax], int cMSize);
void printgraph(int cGraph[cSizeMax][cSizeMax]);
void skew(int cGraph[cSizeMax][cSizeMax]);
int detomit(int cMatrix[cSizeMax][cSizeMax], int cSize, int nOmit);
int detomit(int cMatrix[cSizeMax][cSizeMax], int cSize, int nOmit1, int nOmit2);
void deltatwist(char const* cFeasible1, char* cFeasible2, int nTwist);
void printdeltaind(char* cFeasible);
bool checkdets(int cGraph[][cSizeMax], char* cFeasible);
void setupfields();
int det3(int cMatrix[cSizeMax][cSizeMax], int i, int j, int k);
int mytimes(int i, int j);
int myplus(int i, int j);
void showerror();


int main(int argc, char* argv[])
{
	if (argc != 4)
	{
		showerror();
		return (0);
	}
	cSize = atoi(argv[1]);
	if (cSize < 1 || cSize >6)
	{
		showerror();
		return (0);
	}
	int nNumFields = strlen(argv[2]);
	if (nNumFields > 7)
	{
		showerror();
		return (0);
	}
	int nFieldList[7];
	for (int i = 0;i < nNumFields;i++)
	{
		nFieldList[i] = argv[2][i] - 48;
		if (nFieldList[i] < 2 || nFieldList[i] > 9 || nFieldList[i] == 6)
		{
			showerror();
			return (0);
		}
	}
	if (!strcmp(argv[3], "Skew"))
		bSymmetric = false;
	else if (!strcmp(argv[3], "Symmetric"))
		bSymmetric = true;
	else
	{
		showerror();
		return (0);
	}
	nTwoton = new unsigned long long[nSmallTwoTon[cSizeMax]];
	nTwoton[0] = 1;
	for (int i = 1; i < nSmallTwoTon[cSizeMax]; i++)
		nTwoton[i] = 2 * nTwoton[i - 1];

	setupindicator();
	setupfields();

	char* cFeasible = new char[nSmallTwoTon[cSizeMax]], * cFeasible1 = new char[nSmallTwoTon[cSizeMax]];
	std::cout << "\nStarting size: " << (int)cSize << std::endl;
	unsigned long long* nExamples = new unsigned long long[nConnEven[cSize]];
	unsigned long long* nExamplesTwist = new unsigned long long[nConnEven[cSize]];

	char cInname[400];
	sprintf_s(cInname, 399, "twistevenconn%d.txt", cSize);
	std::ifstream input(cInname);

	char cRead[1000];
	for (int i = 0; i < nConnEven[cSize]; i++)
	{
		input.getline(cRead, 399, '\n');
		nExamples[i] = atoll(cRead);
	}
	input.close();


	memset(cFeasible, 0, nSmallTwoTon[cSizeMax]);
	memset(cFeasible1, 0, nSmallTwoTon[cSizeMax]);
	int nCount = 0;
	for (int i = 0; i < nConnEven[cSize]; i++)
	{
		deltainttofeasible(nExamples[i], cFeasible);
		int nTwist;
		for (nTwist = 0; nTwist < nSmallTwoTon[cSize]; nTwist++)
			if (cFeasible[nTwist])
				break;
		if (nTwist > 0)
		{
			deltatwist(cFeasible, cFeasible1, nTwist);
			memcpy(cFeasible, cFeasible1, nSmallTwoTon[cSizeMax]);
			nExamplesTwist[i] = feasibletoint(cFeasible);
		}
		else
			nExamplesTwist[i] = nExamples[i];
		std::cout << "\nNo: " << i << ". Before Twist: " << nExamples[i] << ". After Twist: " << nExamplesTwist[i] << "." << std::endl;
		printdelta(nExamplesTwist[i]);
		std::cout << "\n";
		int nType[cSizeMax][cSizeMax];
		for (int r = 0;r < cSize;r++)
			for (int c = r + 1;c < cSize;c++)
				nType[r][c] = cFeasible[nSmallTwoTon[r] + nSmallTwoTon[c]] ? NONZERO : ZERO;
		int nL[cSizeMax];
		for (int i = 0;i < cSize;i++)
			nL[i] = i;
		for (int r = 0;r < cSize;r++)
			nType[r][r] = ZERO;
		for (int r = 0;r < cSize;r++)
			for (int c = r + 1;c < cSize;c++)
				if (nType[r][c] == NONZERO && nL[r] != nL[c])
				{
					nType[r][c] = ONE;
					int nMin = nL[r] < nL[c] ? nL[r] : nL[c];
					int nMax = nL[r] < nL[c] ? nL[c] : nL[r];
					for (int k = 0;k < cSize;k++)
						if (nL[k] == nMax)
							nL[k] = nMin;
				}

		int cGraph[cSizeMax][cSizeMax];
		for (int r = 0;r < cSizeMax;r++)
			for (int c = 0;c < cSizeMax;c++)
				cGraph[r][c] = 0;
		for (int cF = 0; cF < nNumFields; cF++)
		{
			cField = nFieldList[cF];
			bool bSuccess = false;
			int nMaxE[cSizeMax][cSizeMax], nMinE[cSizeMax][cSizeMax];
			unsigned int nTotal = 1;
			for (int r = 0;r < cSize;r++)
				for (int c = r + 1; c < cSize; c++)
					switch (nType[r][c])
					{
					case ZERO:
						nMinE[r][c] = 0;
						nMaxE[r][c] = 1;
						break;
					case ONE:
						nMinE[r][c] = 1;
						nMaxE[r][c] = 2;
						break;
					case NONZERO:
						nMinE[r][c] = 1;
						nMaxE[r][c] = cField;
						nTotal *= (cField - 1);
						break;
					}
			for (unsigned int i = 0;i < nTotal;i++)
			{
				int nCopy = i;
				for (int r = 0; r < cSize; r++)
					for (int c = r + 1; c < cSize; c++)
					{
						cGraph[r][c] = nCopy % (nMaxE[r][c] - nMinE[r][c]) + nMinE[r][c];
						nCopy /= (nMaxE[r][c] - nMinE[r][c]);
					}
				skew(cGraph);
				bool bFail = false;
				if (checkdets(cGraph, cFeasible))
				{
					bSuccess = true;
					printgraph(cGraph);
					break;
				}
			}
			if (bSuccess)
			{
				nCount++;
				std::cout << "Representable over GF(" << cField << ")" << std::endl;
				break;
			}
			else
				std::cout << "Not representable over GF(" << cField << ")" << std::endl;
		}
	}
	std::cout << "\n\n";
	std::cout << "Total no representable is: " << nCount << std::endl;
	std::cout << "Press any key to exit";

	_getch();
	return (0);
}

void showerror()
{
	std::cout << "\nCorrect usage is as follows ..." << std::endl;
	std::cout << "Representability-even-GH.exe aaa bbb ccc" << std::endl;
	std::cout << "aaa is an integer between 1 and 6 giving the size of delta-matroids" << std::endl;
	std::cout << "bbb is a  string of between 1 and 7 characters indicating sizes of fields that should be searched over." << std::endl;
	std::cout << "The maximum size field allowed is size 9. A typical input might be 2345789." << std::endl;
	std::cout << "ccc is either Skew or Symmetric to describe the type of representation\n" << std::endl;
}

void deltainttofeasible(unsigned long long nDelta, char* cFeasible)
{
	for (char i = 0; i < nTwoton[cSize]; i++)
	{
		cFeasible[i] = nDelta % 2;
		nDelta /= 2;
	}
}

void setupindicator()
{
	cSetName = new char* [nTwoton[cSizeMax]];
	for (int i = 0; i < nTwoton[cSizeMax]; i++)
	{
		cSetName[i] = new char[cSizeMax + 1];
		memset(cSetName[i], 0, cSizeMax + 1);
	}
	for (int i = 1; i < nTwoton[cSizeMax]; i++)
	{
		int nCount = 0, j = i;
		for (int k = 0; k < cSizeMax; k++)
		{
			if (j % 2)
				cSetName[i][nCount++] = 'a' + k;
			j /= 2;
		}
	}
	cSetName[0][0] = '0';
}


void printdeltaind(char* cFeasible)
{
	for (char c = 0; c < nSmallTwoTon[cSizeMax]; c++)
		if (cOrder[c] < nTwoton[cSize] && cFeasible[cOrder[c]])
			std::cout << cSetName[cOrder[c]] << " ";
}



void printdelta(unsigned long long nDelta)
{
	char* cFeasible = new char[nSmallTwoTon[cSizeMax]];
	deltainttofeasible(nDelta, cFeasible);
	for (char c = 0; c < nSmallTwoTon[cSizeMax]; c++)
		if (cOrder[c] < nTwoton[cSize] && cFeasible[cOrder[c]])
			std::cout << cSetName[cOrder[c]] << " ";
	delete[] cFeasible;
}

int detomit(int cMatrix[cSizeMax][cSizeMax], int cSize, int nOmit)
{
	int cTemp[cSizeMax][cSizeMax];
	for (int i = 0; i < cSizeMax; i++)
		for (int j = 0; j < cSizeMax; j++)
			cTemp[i][j] = 0;
	int nRow = 0, nColumn = 0;
	for (int i = 0; i < cSize; i++)
	{
		if (i == nOmit)
			continue;
		nColumn = 0;
		for (int j = 0; j < cSize; j++)
		{
			if (j == nOmit)
				continue;
			cTemp[nRow][nColumn++] = cMatrix[i][j];
		}
		nRow++;
	}
	//	printgraph(cTemp);
	return determinant(cTemp, cSize - 1);
}

int detomit(int cMatrix[cSizeMax][cSizeMax], int cSize, int nOmit1, int nOmit2)
{
	int cTemp[cSizeMax][cSizeMax];
	for (int i = 0; i < cSizeMax; i++)
		for (int j = 0; j < cSizeMax; j++)
			cTemp[i][j] = 0;
	int nRow = 0, nColumn = 0;
	for (int i = 0; i < cSize; i++)
	{
		if (i == nOmit1 || i == nOmit2)
			continue;
		nColumn = 0;
		for (int j = 0; j < cSize; j++)
		{
			if (j == nOmit1 || j == nOmit2)
				continue;
			cTemp[nRow][nColumn++] = cMatrix[i][j];
		}
		nRow++;
	}
	//	printgraph(cTemp);
	return determinant(cTemp, cSize - 2);
}

int det3(int cMatrix[cSizeMax][cSizeMax], int i, int j, int k)
{
	int prod = mytimes(cMatrix[i][j], mytimes(cMatrix[i][k], cMatrix[j][k]));
	return myplus(prod, prod);
}


int mytimes(int i, int j)
{
	if (cField == 8)
		return nTimes8[i][j];
	if (cField == 9)
		return nTimes9[i][j];
	if (cField == 4)
		return nTimes4[i][j];
	else return ((i * j) % cField);
}



int myplus(int i, int j)
{
	if (cField == 8)
		return nPlus8[i][j];
	if (cField == 9)
		return nPlus9[i][j];
	if (cField == 4)
		return nPlus4[i][j];
	else return ((i + j) % cField);
}




int determinant(int cMatrix[cSizeMax][cSizeMax], int cMSize)
{
	int nDet = 1;
	int** nCopy = new int* [cMSize];
	for (int i = 0; i < cMSize; i++)
		nCopy[i] = new int[cMSize];

	for (int i = 0; i < cMSize; i++)
		for (int j = 0; j < cMSize; j++)
			nCopy[i][j] = cMatrix[i][j];
	for (int j = 0; j < cMSize; j++)
	{
		int nPivotRow = -1;
		for (int i = j; i < cMSize; i++)
			if (nCopy[i][j] > 0)
			{
				nPivotRow = i;
				break;
			}
		if (nPivotRow == -1)
		{
			for (int i = 0; i < cMSize; i++)
				delete[] nCopy[i];
			delete[] nCopy;
			return 0;
		}


		if (nPivotRow > j)
		{
			int* nTemp = nCopy[nPivotRow];
			nCopy[nPivotRow] = nCopy[j];
			nCopy[j] = nTemp;
		}
		if (nCopy[j][j] != 1)
		{
			int nMult = nMultInv[cField][nCopy[j][j]];
			nDet = mytimes(nDet, nCopy[j][j]);
			for (int k = j; k < cMSize; k++)
				nCopy[j][k] = mytimes(nCopy[j][k], nMult);
		}
		if (nCopy[j][j] != 1)
			std::cout << "\n\nMajor Error!!!!";

		for (int i = j + 1; i < cMSize; i++)
			if (nCopy[i][j] != 0)
			{
				int nMult = nAddInv[cField][nCopy[i][j]];
				for (int k = j; k < cMSize; k++)
					nCopy[i][k] = myplus(nCopy[i][k], mytimes(nCopy[j][k], nMult));
			}
	}
	for (int i = 0; i < cMSize; i++)
		delete[] nCopy[i];
	delete[] nCopy;
	return nDet;
}

void printgraph(int cGraph[cSizeMax][cSizeMax])
{
	std::cout << "\n";
	for (int i = 0; i < cSize; i++)
	{
		std::cout << "\n";
		for (int j = 0; j < cSize; j++)
			std::cout << cGraph[i][j] << " ";
	}
	std::cout << "\n";
}

void skew(int cGraph[cSizeMax][cSizeMax])
{
	for (int i = 0; i < cSize; i++)
		for (int j = i + 1; j < cSize; j++)
			if (bSymmetric)
				cGraph[j][i] = cGraph[i][j];
			else
				cGraph[j][i] = nAddInv[cField][cGraph[i][j]];

}

void deltatwist(char const* cFeasible1, char* cFeasible2, int nTwist)
{
	for (char i = 0; i < nTwoton[cSize]; i++)
		cFeasible2[i ^ nTwist] = cFeasible1[i];
}

unsigned long long feasibletoint(char* cFeasible)
{
	unsigned long long nTotal = 0;
	for (char i = 0; i < nTwoton[cSize]; i++)
		nTotal += nTwoton[i] * cFeasible[i];
	return nTotal;
}

bool checkdets(int cGraph[][cSizeMax], char* cFeasible)
{
	if (cSize >= 3 && (cSize % 2 == 0 || bSymmetric))
		if ((determinant(cGraph, cSize) > 0) != cFeasible[nSmallTwoTon[cSize] - 1])
			return false;// check whole determinant
	if (cSize >= 4 && (cSize % 2 == 1 || bSymmetric))
	{
		for (int i = 0;i < cSize;i++)
			if ((detomit(cGraph, cSize, i) > 0) != cFeasible[nSmallTwoTon[cSize] - 1 - nSmallTwoTon[i]])
				return false;
	} // check omit one
	if (cSize >= 5 && (cSize % 2 == 0 || bSymmetric))
	{
		for (int i = 0; i < cSize; i++)
			for (int j = i + 1; j < cSize; j++)
				if ((detomit(cGraph, cSize, i, j) > 0) != cFeasible[nSmallTwoTon[cSize] - 1 - nSmallTwoTon[i] - nSmallTwoTon[j]])
					return false; // check omit two
	}
	if (cSize == 6 && bSymmetric)
	{
		for (int i = 0;i < 6;i++)
			for (int j = i + 1;j < 6;j++)
				for (int k = j + 1;k < 6;k++)
					if (det3(cGraph, i, j, k) > 0)
						return false; // check size three

	}
	return true;
}

void setupfields()
{
	nAddInv = new int* [10];
	nMultInv = new int* [10];
	for (int i = 0; i < 10; i++)
	{
		if (i == 2 || i == 3 || i == 4 || i == 5 || i >= 7)
		{
			nAddInv[i] = new int[i];
			nMultInv[i] = new int[i];
			if (i != 4 && i != 9 && i != 8)
				for (int j = 0; j < i; j++)
					nAddInv[i][j] = (i - j) % i;
			if (i == 4 || i == 8)
				for (int j = 0; j < i; j++)
					nAddInv[i][j] = j;
			if (i == 9)
			{
				nAddInv[i][0] = 0;
				nAddInv[i][1] = 2;
				nAddInv[i][2] = 1;
				nAddInv[i][3] = 6;
				nAddInv[i][4] = 8;
				nAddInv[i][5] = 7;
				nAddInv[i][6] = 3;
				nAddInv[i][7] = 5;
				nAddInv[i][8] = 4;
			}
		}
	}
	nMultInv[2][1] = 1;
	nMultInv[3][1] = 1;
	nMultInv[3][2] = 2;
	nMultInv[4][1] = 1;
	nMultInv[4][2] = 3;
	nMultInv[4][3] = 2;
	nMultInv[5][1] = 1;
	nMultInv[5][2] = 3;
	nMultInv[5][3] = 2;
	nMultInv[5][4] = 4;
	nMultInv[7][1] = 1;
	nMultInv[7][2] = 4;
	nMultInv[7][3] = 5;
	nMultInv[7][4] = 2;
	nMultInv[7][5] = 3;
	nMultInv[7][6] = 6;
	nMultInv[8][1] = 1;
	nMultInv[8][2] = 5;
	nMultInv[8][3] = 6;
	nMultInv[8][4] = 7;
	nMultInv[8][5] = 2;
	nMultInv[8][6] = 3;
	nMultInv[8][7] = 4;
	nMultInv[9][1] = 1;
	nMultInv[9][2] = 2;
	nMultInv[9][3] = 6;
	nMultInv[9][4] = 5;
	nMultInv[9][5] = 4;
	nMultInv[9][6] = 3;
	nMultInv[9][7] = 8;
	nMultInv[9][8] = 7;

	for (int i = 0; i < 8; i++)
	{
		if (i == 2 || i == 3 || i == 5 || i == 7)
		{
			for (int j = 0; j < i; j++)
				if ((j + nAddInv[i][j]) % i != 0)
					std::cout << "\n\n" << i << " " << j << " Add Major Error!!!!!";
			for (int j = 1; j < i; j++)
				if ((j * nMultInv[i][j]) % i != 1)
					std::cout << "\n\n" << i << " " << j << " Mult Major Error!!!!!";
		}
	}
}

