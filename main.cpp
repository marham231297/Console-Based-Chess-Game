#include <iostream>
#include <string>
#include <windows.h>
#include <list>
#include <utility>

using namespace std;
bool pawnmoved = false;

bool turn = true;

bool pieceselect = false;

bool redcheck = false;
bool bluecheck = false;

string pieces[8][8] = { {"R1", "K1", "B1", "K", "Q", "B2", "K2", "R2"}, {"P1", "P2", "P3", "P4", "P5", "P6", "P7", "P8"} };

list<pair<int, int>> color1 = { {1,1},{1,2},{1,3},{1,4},{1,5},{1,6},{1,7},{1,8},{2,1},{2,2},{2,3},{2,4},{2,5},{2,6},{2,7},{2,8} };
list<pair<int, int>> color2 = { {7,1},{7,2},{7,3},{7,4},{7,5},{7,6},{7,7},{7,8},{8,1},{8,2},{8,3},{8,4},{8,5},{8,6},{8,7},{8,8} };
list<pair<int, int>> moverange;
list<string> bluepawns = { "P1","P2","P3","P4","P5","P6","P7","P8" };
list<string> redpawns = { "P1","P2","P3","P4","P5","P6","P7","P8" };
list<pair<int, int>> bluebishop;
list<pair<int, int>> redbishop;
list<pair<int, int>> bluerook;
list<pair<int, int>> redrook;
list<pair<int, int>> blueknight;
list<pair<int, int>> redknight;
list<pair<int, int>> redpawn;
list<pair<int, int>> bluepawn;

void chessboard(string(&arr)[9][9])
{
    for (int i = 1; i < 9; i++)
    {
        for (int j = 1; j < 9; j++)
        {
            arr[i][j] = "0";
        }
    }
    for (int i = 1, k = 8, l = 0; i < 3; i++, k--, l++)
    {
        for (int j = 1, m = 0; j < 9; j++, m++)
        {
            arr[i][j] = pieces[l][m];
            arr[k][j] = pieces[l][m];
        }
    }
    for (int i = 0; i < 9; i++)
    {
        arr[0][i] = to_string(i);
        arr[i][0] = to_string(i);
    }
}

void check(string(&arr)[9][9]);
void movecheck(string(&arr)[9][9]);

void kingsmoverange(string(&arr)[9][9], int i, int j)
{
    moverange.push_back(make_pair(i - 1, j - 1));
    moverange.push_back(make_pair(i - 1, j + 1));
    moverange.push_back(make_pair(i + 1, j - 1));
    moverange.push_back(make_pair(i + 1, j + 1));
    moverange.push_back(make_pair(i - 1, j));
    moverange.push_back(make_pair(i + 1, j));
    moverange.push_back(make_pair(i, j - 1));
    moverange.push_back(make_pair(i, j + 1));
}

int king(string(&arr)[9][9], string a, int i, int j, int b, int c)
{
    int s = 0;
    if (b == (i - 1) && c == (j - 1) || b == (i - 1) && c == (j + 1) || b == (i + 1) && c == (j - 1) || b == (i + 1) && c == (j + 1) || b == (i - 1) && c == j || b == (i + 1) && c == j || b == i && c == (j + 1) || b == i && c == (j - 1))
        s++;
    if (s > 0)
    {
        arr[i][j] = "0";
        arr[b][c] = a;
        if (turn)
        {
            movecheck(arr);
            check(arr);
            if (bluecheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
        else
        {
            movecheck(arr);
            check(arr);
            if (redcheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
    }
    else
        return 0;
}

int pawn(string(&arr)[9][9], string a, int i, int j, int b, int c)
{
    int s = 0;
    int q = 0;
    if (turn)
    {
        // Check if the pawn is in bluepawns
        for (const auto& pawn : bluepawns)
        {
            if (a == pawn)
            {
                q++;
                break;
            }
        }
        if (q > 0)
        {
            if (arr[i + 2][j] == "0" && b == (i + 2) && c == j || arr[i + 1][j] == "0" && b == (i + 1) && c == j || arr[i + 1][j - 1] != "0" && b == (i + 1) && c == (j - 1) || arr[i + 1][j + 1] != "0" && b == (i + 1) && c == (j + 1))
                s++;
        }
        else
        {
            if (arr[i + 1][j] == "0" && b == (i + 1) && c == j || arr[i + 1][j - 1] != "0" && b == (i + 1) && c == (j - 1) || arr[i + 1][j + 1] != "0" && b == (i + 1) && c == (j + 1))
                s++;
        }
        if (s > 0)
        {
            arr[i][j] = "0";
            arr[b][c] = a;
            movecheck(arr);
            check(arr);
            if (bluecheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
            {
                bluepawns.remove(a);
                return 1;
            }
        }
        else
            return 0;
    }
    else
    {
        // Check if the pawn is in redpawns
        for (const auto& pawn : redpawns)
        {
            if (a == pawn)
            {
                q++;
                break;
            }
        }
        if (q > 0)
        {
            if (arr[i - 2][j] == "0" && b == (i - 2) && c == j || arr[i - 1][j] == "0" && b == (i - 1) && c == j || arr[i - 1][j - 1] != "0" && b == (i - 1) && c == (j - 1) || arr[i - 1][j + 1] != "0" && b == (i - 1) && c == (j + 1))
                s++;
        }
        else
        {
            if (arr[i - 1][j] == "0" && b == (i - 1) && c == j || arr[i - 1][j - 1] != "0" && b == (i - 1) && c == (j - 1) || arr[i - 1][j + 1] != "0" && b == (i - 1) && c == (j + 1))
                s++;
        }
        if (s > 0)
        {
            arr[i][j] = "0";
            arr[b][c] = a;
            movecheck(arr);
            check(arr);
            if (redcheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
            {
                redpawns.remove(a);
                return 1;
            }
        }
        else
            return 0;
    }
}

void pawnsmoverange(string(&arr)[9][9], int i, int j, string a)
{
    int q = 0;
    if (turn)
    {
        for (const auto& pawn : bluepawns)
        {
            if (a == pawn)
            {
                q++;
                break;
            }
        }
        if (q > 0)
        {
            moverange.push_back(make_pair(i + 2, j));
            moverange.push_back(make_pair(i + 1, j));
        }
        else
        {
            moverange.push_back(make_pair(i + 1, j));
        }
    }
    else
    {
        for (const auto& pawn : redpawns)
        {
            if (a == pawn)
            {
                q++;
                break;
            }
        }
        if (q > 0)
        {
            moverange.push_back(make_pair(i - 2, j));
            moverange.push_back(make_pair(i - 1, j));
        }
        else
        {
            moverange.push_back(make_pair(i - 1, j));
        }
    }
}

void pawnmovecheck(string(&arr)[9][9], int i, int j)
{
    if (turn)
    {
        redpawn.push_back(make_pair(i - 1, j - 1));
        redpawn.push_back(make_pair(i - 1, j + 1));
    }
    else
    {
        bluepawn.push_back(make_pair(i + 1, j + 1));
        bluepawn.push_back(make_pair(i + 1, j - 1));
    }
}

int knight(string(&arr)[9][9], string a, int i, int j, int b, int c)
{
    int s = 0;
    if (b == (i - 1) && c == (j - 2) || b == (i - 2) && c == (j - 1) || b == (i - 2) && c == (j + 1) || b == (i - 1) && c == (j + 2) || b == (i + 1) && c == (j - 2) || b == (i + 2) && c == (j - 1) || b == (i + 2) && c == (j + 1) || b == (i + 1) && c == (j + 2))
    {
        s++;
    }
    if (s > 0)
    {
        arr[i][j] = "0";
        arr[b][c] = a;
        if (turn)
        {
            movecheck(arr);
            check(arr);
            if (bluecheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
        else
        {
            movecheck(arr);
            check(arr);
            if (redcheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
    }
    else
    {
        return 0;
    }
}

void knightsmoverange(string(&arr)[9][9], int i, int j)
{
    moverange.push_back(make_pair(i - 1, j - 2));
    moverange.push_back(make_pair(i - 2, j - 1));
    moverange.push_back(make_pair(i - 2, j + 1));
    moverange.push_back(make_pair(i - 1, j + 2));
    moverange.push_back(make_pair(i + 1, j - 2));
    moverange.push_back(make_pair(i + 2, j - 1));
    moverange.push_back(make_pair(i + 2, j + 1));
    moverange.push_back(make_pair(i + 1, j + 2));
}

void knightmovecheck(string(&arr)[9][9], int i, int j)
{
    if (turn)
    {
        redknight.push_back(make_pair(i - 1, j - 2));
        redknight.push_back(make_pair(i - 2, j - 1));
        redknight.push_back(make_pair(i - 2, j + 1));
        redknight.push_back(make_pair(i - 1, j + 2));
        redknight.push_back(make_pair(i + 1, j - 2));
        redknight.push_back(make_pair(i + 2, j - 1));
        redknight.push_back(make_pair(i + 2, j + 1));
        redknight.push_back(make_pair(i + 1, j + 2));
    }
    else
    {
        blueknight.push_back(make_pair(i - 1, j - 2));
        blueknight.push_back(make_pair(i - 2, j - 1));
        blueknight.push_back(make_pair(i - 2, j + 1));
        blueknight.push_back(make_pair(i - 1, j + 2));
        blueknight.push_back(make_pair(i + 1, j - 2));
        blueknight.push_back(make_pair(i + 2, j - 1));
        blueknight.push_back(make_pair(i + 2, j + 1));
        blueknight.push_back(make_pair(i + 1, j + 2));
    }
}

int bishop(string(&arr)[9][9], string a, int i, int j, int b, int c)
{
    int s = 0;
    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i - k) == coord.first && (j - k) == coord.second)
                {
                    if (b == (i - k) && c == (j - k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i - k][j - k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i - k) == coord.first && (j - k) == coord.second)
                {
                    if (b == (i - k) && c == (j - k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i - k][j - k] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i - k) == coord.first && (j + k) == coord.second)
                {
                    if (b == (i - k) && c == (j + k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i - k][j + k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i - k) == coord.first && (j + k) == coord.second)
                {
                    if (b == (i - k) && c == (j + k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i - k][j + k] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i + k) == coord.first && (j + k) == coord.second)
                {
                    if (b == (i + k) && c == (j + k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i + k][j + k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i + k) == coord.first && (j + k) == coord.second)
                {
                    if (b == (i + k) && c == (j + k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i + k][j + k] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i + k) == coord.first && (j - k) == coord.second)
                {
                    if (b == (i + k) && c == (j - k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i + k][j - k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i + k) == coord.first && (j - k) == coord.second)
                {
                    if (b == (i + k) && c == (j - k))
                    {
                        s++;
                    }
                }
            }
            if (s > 0 || arr[i + k][j - k] != "0")
                break;
            s++;
        }
    }

    if (s > 0)
    {
        arr[i][j] = "0";
        arr[b][c] = a;
        if (turn)
        {
            movecheck(arr);
            check(arr);
            if (bluecheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
        else
        {
            movecheck(arr);
            check(arr);
            if (redcheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            else
                return 1;
        }
    }
    else
    {
        return 0;
    }
}

void bishopsmoverange(string(&arr)[9][9], int i, int j)
{
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j - k] == "0")
        {
            moverange.push_back(make_pair(i - k, j - k));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j + k] == "0")
        {
            moverange.push_back(make_pair(i + k, j + k));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j + k] == "0")
        {
            moverange.push_back(make_pair(i - k, j + k));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j - k] == "0")
        {
            moverange.push_back(make_pair(i + k, j - k));
        }
        else
            break;
    }
}

void bishopmovecheck(string(&arr)[9][9], int i, int j)
{
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j - k] == "0" || arr[i - k][j - k] == "K")
        {
            if (turn)
            {
                redbishop.push_back(make_pair(i - k, j - k));
            }
            else
            {
                bluebishop.push_back(make_pair(i - k, j - k));
            }
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j + k] == "0" || arr[i + k][j + k] == "K")
        {
            if (turn)
            {
                redbishop.push_back(make_pair(i + k, j + k));
            }
            else
            {
                bluebishop.push_back(make_pair(i + k, j + k));
            }
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j + k] == "0" || arr[i - k][j + k] == "K")
        {
            if (turn)
            {
                redbishop.push_back(make_pair(i - k, j + k));
            }
            else
            {
                bluebishop.push_back(make_pair(i - k, j + k));
            }
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j - k] == "0" || arr[i + k][j - k] == "K")
        {
            if (turn)
            {
                redbishop.push_back(make_pair(i + k, j - k));
            }
            else
            {
                bluebishop.push_back(make_pair(i + k, j - k));
            }
        }
        else
            break;
    }
}

int rook(string(&arr)[9][9], string a, int i, int j, int b, int c)
{
    int q = 0, s = 0;

    // Check all four directions
    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i - k) == coord.first && j == coord.second)
                {
                    if (b == (i - k) && c == j)
                        s++;
                }
            }
            if (s > 0 || arr[i - k][j] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i - k) == coord.first && j == coord.second)
                {
                    if (b == (i - k) && c == j)
                        s++;
                }
            }
            if (s > 0 || arr[i - k][j] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if ((i + k) == coord.first && j == coord.second)
                {
                    if (b == (i + k) && c == j)
                        s++;
                }
            }
            if (s > 0 || arr[i + k][j] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if ((i + k) == coord.first && j == coord.second)
                {
                    if (b == (i + k) && c == j)
                        s++;
                }
            }
            if (s > 0 || arr[i + k][j] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if (i == coord.first && (j + k) == coord.second)
                {
                    if (b == i && c == (j + k))
                        s++;
                }
            }
            if (s > 0 || arr[i][j + k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if (i == coord.first && (j + k) == coord.second)
                {
                    if (b == i && c == (j + k))
                        s++;
                }
            }
            if (s > 0 || arr[i][j + k] != "0")
                break;
            s++;
        }
    }

    for (int k = 1; k < 9; k++)
    {
        if (turn)
        {
            for (const auto& coord : color2)
            {
                if (i == coord.first && (j - k) == coord.second)
                {
                    if (b == i && c == (j - k))
                        s++;
                }
            }
            if (s > 0 || arr[i][j - k] != "0")
                break;
            s++;
        }
        else
        {
            for (const auto& coord : color1)
            {
                if (i == coord.first && (j - k) == coord.second)
                {
                    if (b == i && c == (j - k))
                        s++;
                }
            }
            if (s > 0 || arr[i][j - k] != "0")
                break;
            s++;
        }
    }

    if (s > 0)
    {
        arr[i][j] = "0";
        arr[b][c] = a;
        if (turn)
        {
            movecheck(arr);
            check(arr);
            if (bluecheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            return 1;
        }
        else
        {
            movecheck(arr);
            check(arr);
            if (redcheck)
            {
                arr[i][j] = a;
                arr[b][c] = "0";
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

void rooksmoverange(string(&arr)[9][9], int i, int j)
{
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j] == "0")
            moverange.push_back(make_pair(i - k, j));
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j] == "0")
            moverange.push_back(make_pair(i + k, j));
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i][j + k] == "0")
            moverange.push_back(make_pair(i, j + k));
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i][j - k] == "0")
            moverange.push_back(make_pair(i, j - k));
        else
            break;
    }
}

void rookmovecheck(string(&arr)[9][9], int i, int j)
{
    for (int k = 1; k < 9; k++)
    {
        if (arr[i - k][j] == "0" || arr[i - k][j] == "K")
        {
            if (turn)
                redrook.push_back(make_pair(i - k, j));
            else
                bluerook.push_back(make_pair(i - k, j));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i + k][j] == "0" || arr[i + k][j] == "K")
        {
            if (turn)
                redrook.push_back(make_pair(i + k, j));
            else
                bluerook.push_back(make_pair(i + k, j));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i][j + k] == "0" || arr[i][j + k] == "K")
        {
            if (turn)
                redrook.push_back(make_pair(i, j + k));
            else
                bluerook.push_back(make_pair(i, j + k));
        }
        else
            break;
    }
    for (int k = 1; k < 9; k++)
    {
        if (arr[i][j - k] == "0" || arr[i][j - k] == "K")
        {
            if (turn)
                redrook.push_back(make_pair(i, j - k));
            else
                bluerook.push_back(make_pair(i, j - k));
        }
        else
            break;
    }
}

void print(string(&ar)[9][9])
{
    int p = 0;
    HANDLE color;
    color = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            for (const auto& coord : color1)
            {
                if (ar[i][j] != "0" && i == coord.first && j == coord.second)
                {
                    p = 11;
                    break;
                }
            }
            for (const auto& coord : color2)
            {
                if (ar[i][j] != "0" && i == coord.first && j == coord.second)
                {
                    p = 12;
                    break;
                }
            }
            if (ar[i][j] == "0")
            {
                p = 15;
            }
            if (pieceselect)
            {
                for (const auto& coord : moverange)
                {
                    if (ar[i][j] == "0" && i == coord.first && j == coord.second)
                    {
                        p = 10;
                        break;
                    }
                }
            }
            SetConsoleTextAttribute(color, p);
            cout << ar[i][j] << "\t";
        }
        cout << endl << endl;
    }

    moverange.clear();
    pieceselect = !pieceselect;
}

void check(string(&arr)[9][9])
{
    if (turn)
    {
        int q = 0;
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color1)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == "K")
                        {
                            for (const auto& rb : redbishop)
                                if (i == rb.first && j == rb.second)
                                    q++;

                            for (const auto& rr : redrook)
                                if (i == rr.first && j == rr.second)
                                    q++;

                            for (const auto& rk : redknight)
                                if (i == rk.first && j == rk.second)
                                    q++;

                            for (const auto& rp : redpawn)
                                if (i == rp.first && j == rp.second)
                                    q++;
                        }
                    }
                }
            }
        }
        bluecheck = (q > 0);
    }
    else
    {
        int q = 0;
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color2)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == "K")
                        {
                            for (const auto& bb : bluebishop)
                                if (i == bb.first && j == bb.second)
                                    q++;

                            for (const auto& br : bluerook)
                                if (i == br.first && j == br.second)
                                    q++;

                            for (const auto& bk : blueknight)
                                if (i == bk.first && j == bk.second)
                                    q++;

                            for (const auto& bp : bluepawn)
                                if (i == bp.first && j == bp.second)
                                    q++;
                        }
                    }
                }
            }
        }
        redcheck = (q > 0);
    }
}

void movecheck(string(&arr)[9][9])
{
    if (turn)
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color2)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == "B1" || arr[i][j] == "B2")
                            bishopmovecheck(arr, i, j);

                        if (arr[i][j] == "R1" || arr[i][j] == "R2")
                            rookmovecheck(arr, i, j);

                        if (arr[i][j] == "Q")
                        {
                            bishopmovecheck(arr, i, j);
                            rookmovecheck(arr, i, j);
                        }

                        if (arr[i][j] == "K1" || arr[i][j] == "K2")
                            knightmovecheck(arr, i, j);

                        if (arr[i][j].find('P') != string::npos)
                            pawnmovecheck(arr, i, j);
                    }
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color1)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == "B1" || arr[i][j] == "B2")
                            bishopmovecheck(arr, i, j);

                        if (arr[i][j] == "R1" || arr[i][j] == "R2")
                            rookmovecheck(arr, i, j);

                        if (arr[i][j] == "Q")
                        {
                            bishopmovecheck(arr, i, j);
                            rookmovecheck(arr, i, j);
                        }

                        if (arr[i][j] == "K1" || arr[i][j] == "K2")
                            knightmovecheck(arr, i, j);

                        if (arr[i][j].find('P') != string::npos)
                            pawnmovecheck(arr, i, j);
                    }
                }
            }
        }
    }
}

void move(string(&arr)[9][9])
{
    HANDLE color = GetStdHandle(STD_OUTPUT_HANDLE);

    if (turn)
    {
        if (bluecheck)
        {
            cout << "Blue's king is in check" << endl;
        }
        redbishop.clear();
        redrook.clear();
        redknight.clear();
        redpawn.clear();
        SetConsoleTextAttribute(color, 11);
        cout << "Select Your Piece Blue" << endl;
    }
    else
    {
        if (redcheck)
        {
            cout << "Red's king is in check" << endl;
        }
        bluebishop.clear();
        bluerook.clear();
        blueknight.clear();
        bluepawn.clear();
        SetConsoleTextAttribute(color, 12);
        cout << "Select Your Piece Red" << endl;
    }

    string a;
    int f = -1, b = 0, c = 0;

    cin >> a;

    if (turn)
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color1)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == a)
                        {
                            // Handle piece move ranges and display
                            if (a == "R1" || a == "R2")
                                rooksmoverange(arr, i, j);
                            else if (a == "B1" || a == "B2")
                                bishopsmoverange(arr, i, j);
                            else if (a == "Q")
                            {
                                bishopsmoverange(arr, i, j);
                                rooksmoverange(arr, i, j);
                            }
                            else if (a == "K1" || a == "K2")
                                knightsmoverange(arr, i, j);
                            else if (a == "P1" || a == "P2" || a == "P3" || a == "P4" || a == "P5" || a == "P6" || a == "P7" || a == "P8")
                                pawnsmoverange(arr, i, j, a);
                            else if (a == "K")
                                kingsmoverange(arr, i, j);
                            system("cls");
                            print(arr);
                            SetConsoleTextAttribute(color, 12);
                            cout << "Select Row: ";
                            cin >> b;
                            cout << "Select Column: ";
                            cin >> c;

                            // Check if the move is valid
                            if (find(color1.begin(), color1.end(), make_pair(b, c)) != color1.end())
                            {
                                cout << "Wrong Move" << endl;
                                break;
                            }

                            if (a == "B1" || a == "B2")
                                f = bishop(arr, a, i, j, b, c);
                            else if (a == "R1" || a == "R2")
                                f = rook(arr, a, i, j, b, c);
                            else if (a == "K1" || a == "K2")
                                f = knight(arr, a, i, j, b, c);
                            else if (a == "Q")
                            {
                                f = bishop(arr, a, i, j, b, c);
                                if (f == 0)
                                    f = rook(arr, a, i, j, b, c);
                            }
                            else if (a.find('P') != string::npos)
                                f = pawn(arr, a, i, j, b, c);
                            else if (a == "K")
                                f = king(arr, a, i, j, b, c);

                            if (f == 1)
                            {
                                pawnmoved = true;
                                color1.remove(make_pair(i, j));
                                color1.push_back(make_pair(b, c));
                                color2.remove(make_pair(b, c));
                                break;
                            }
                            else
                            {
                                cout << "Wrong Move" << endl;
                                break;
                            }
                        }
                    }
                }
                if (f >= 0)
                    break;
            }
            if (f >= 0)
                break;
        }
        if (f > 0)
            turn = false;
    }
    else
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                for (const auto& coord : color2)
                {
                    if (arr[i][j] != "0" && i == coord.first && j == coord.second)
                    {
                        if (arr[i][j] == a)
                        {
                            // Handle piece move ranges and display
                            if (a == "R1" || a == "R2")
                                rooksmoverange(arr, i, j);
                            else if (a == "B1" || a == "B2")
                                bishopsmoverange(arr, i, j);
                            else if (a == "Q")
                            {
                                bishopsmoverange(arr, i, j);
                                rooksmoverange(arr, i, j);
                            }
                            else if (a == "K1" || a == "K2")
                                knightsmoverange(arr, i, j);
                            else if (a.find('P') != string::npos)
                                pawnsmoverange(arr, i, j, a);
                            else if (a == "K")
                                kingsmoverange(arr, i, j);
                            system("cls");
                            print(arr);
                            SetConsoleTextAttribute(color, 11);
                            cout << "Select Row: ";
                            cin >> b;
                            cout << "Select Column: ";
                            cin >> c;

                            // Check if the move is valid
                            if (find(color2.begin(), color2.end(), make_pair(b, c)) != color2.end())
                            {
                                cout << "Wrong Move" << endl;
                                break;
                            }

                            if (a == "B1" || a == "B2")
                                f = bishop(arr, a, i, j, b, c);
                            else if (a == "R1" || a == "R2")
                                f = rook(arr, a, i, j, b, c);
                            else if (a == "K1" || a == "K2")
                                f = knight(arr, a, i, j, b, c);
                            else if (a == "Q")
                            {
                                f = bishop(arr, a, i, j, b, c);
                                if (f == 0)
                                    f = rook(arr, a, i, j, b, c);
                            }
                            else if (a.find('P') != string::npos)
                                f = pawn(arr, a, i, j, b, c);
                            else if (a == "K")
                                f = king(arr, a, i, j, b, c);

                            if (f == 1)
                            {
                                pawnmoved = true;
                                color2.remove(make_pair(i, j));
                                color2.push_back(make_pair(b, c));
                                color1.remove(make_pair(b, c));
                                break;
                            }
                            else
                            {
                                cout << "Wrong Move" << endl;
                                break;
                            }
                        }
                    }
                }
                if (f >= 0)
                    break;
            }
            if (f >= 0)
                break;
        }
        if (f > 0)
            turn = true;
    }
}

int main()
{
    cout << "Press 1 to continue Or 2 to exit" << endl;
    cout << "Your Choice: ";
    int choice;
    cin >> choice;
    system("cls");

    if (choice == 1)
    {
        string arr[9][9];
        chessboard(arr);
        print(arr);

        for (int i = 0; i < 20; i++)
        {
            movecheck(arr);
            check(arr);
            move(arr);
            Sleep(2000);
            system("cls");
            print(arr);
        }
    }
    else
    {
        return 0;
    }
}

