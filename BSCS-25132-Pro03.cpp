#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

const int s = 8; // size for row and col of board ! 
char board[s][s];
int player = 0;
int move_count = 0;
int undo_count = 0;

char board_history[100][8][8];
const int moves = 50;
int totalMoves = 0;
int currentMove = 0;



struct Move
{
    int sr, sc, dr, dc;
    char captured;
};

Move history[100];
int moveCount = 0; 

void setColor(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, k);
}

void header_invite()
{
    setColor(14);
    cout << "\t\t+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+" << endl;
    
    setColor(11);
    cout << "\t\t| (:                                                            :) |" << endl;
    
    setColor(10);
    cout << "\t\t|             WELCOME TO CHESS GAME BY ABDULLAH                    |" << endl;
    
    setColor(11);
    cout << "\t\t| (:                                                            :) |" << endl;
    
    setColor(14);
    cout << "\t\t+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+" << endl;

    cout << endl;

    setColor(7);
}


bool is_inside(int r, int c)
{
    if (r < 0 || r >= 8 || c < 0 || c >= 8)
    {
        cout << "Out of the board! Please TRY AGAIN!" << endl;
        return false;
    }
    return true;
}

bool isWhitePiece(char p)
{
    return (p >= 'a' && p <= 'z');
}

bool isBlackPiece(char p)
{
    return (p >= 'A' && p <= 'Z');
}

int absolute_value(int n)
{
    if (n < 0)
    {
        return -n;
    }
    else
    {
        return n;
    }
}

void load_board(char filename[])
{
    ifstream fin(filename);

    char ch;

    if (!fin)
    {
        cout << "File NOT FOUND ! " << endl;
        return;
    }

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            fin >> ch;
            board[i][j] = ch;
        }
    }

}
void displayBoard(char board[8][8], bool hint[8][8], int sr, int sc)
{
    header_invite();

    cout << endl << endl;

    setColor(14);
    cout << "      1   2   3   4   5   6   7   8" << endl;
    setColor(7);
    
    cout << "    +---+---+---+---+---+---+---+---+" << endl;

    for (int i = 0; i < 8; i++)
    {
        setColor(14);
        cout << "  " << i + 1 << " |";
        setColor(7);

        for (int j = 0; j < 8; j++)
        {
            // Determine square color
            bool isWhiteSquare = (i + j) % 2 == 0;
            
            // ANSI escape codes for background colors
            if (isWhiteSquare)
                cout << "\033[47m";  // White background
            else
                cout << "\033[40m";  // Black background

            // Your existing logic for piece colors
            if (hint[i][j])
                cout << "\033[32m";  // Green text
            else if (i == sr && j == sc)
                cout << "\033[91m";  // Bright red text
            else if (isWhitePiece(board[i][j]))
                cout << "\033[97m";  // Bright white text
            else if (isBlackPiece(board[i][j]))
                cout << "\033[90m";  // Dark gray text
            else
                cout << (isWhiteSquare ? "\033[30m" : "\033[37m");  // Black text on white squares, white text on black squares

            cout << " " << board[i][j] << " \033[0m|";
        }

        cout << endl;
        cout << "    +---+---+---+---+---+---+---+---+" << endl;
    }

    setColor(7);
}


bool is_path_clear(char board[8][8], int sr, int sc, int dr, int dc)
{
    int rStep;

    if (dr > sr)
    {
        rStep = 1;
    }
    else if (dr < sr)
    {
        rStep = -1;
    }
    else
    {
        rStep = 0;
    }

    int cStep;

    if (dc > sc)
    {
        cStep = 1;
    }
    else if (dc < sc)
    {
        cStep = -1;
    }
    else
    {
        cStep = 0;
    }

    sr = sr + rStep;
    sc = sc + cStep;

    while (sr != dr || sc != dc)
    {
        if (board[sr][sc] != '.')
        {
            return false;
        }

        sr = sr + rStep;
        sc = sc + cStep;
    }

    return true;
}

bool is_pawn_valid(char board[8][8], int sr, int sc, int dr, int dc, bool white)
{
    int step;

    if (white)
    {
        step = -1;
    }
    else
    {
        step = 1;
    }

    if (sc == dc && board[dr][dc] == '.')
    {
        if (dr - sr == step)
        {
            return true;
        }

        if ((white && sr == 6) || (!white && sr == 1))
        {
            if (dr - sr == 2 * step && board[sr + step][sc] == '.' && board[sr + 3*step][sc] == '.')
            {
                return true;
            }
        }
    }

    if (dr - sr == step)
    {
        if (dc == sc + 1 || dc == sc - 1)
        {
            if (board[dr][dc] != '.')
            {
                return true;
            }
        }
    }

    return false;
}

bool is_rook_valid(char board[8][8], int sr, int sc, int dr, int dc)
{
    if ((sr == dr || sc == dc) && is_path_clear(board, sr, sc, dr, dc))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool is_bishop_valid(char board[8][8], int sr, int sc, int dr, int dc)
{
    int dr_diff, dc_diff;

    if (sr > dr)
        dr_diff = sr - dr;
    else
        dr_diff = dr - sr;

    if (sc > dc)
        dc_diff = sc - dc;
    else
        dc_diff = dc - sc;

    if (dr_diff == dc_diff && is_path_clear(board, sr, sc, dr, dc))
    {
        return true;
    }

    return false;

}

bool is_knight_valid(char board[8][8], int sr, int sc, int dr, int dc)
{
    int r_dif, c_dif;

    if (sr > dr)
    {
        r_dif = sr - dr;
    }
    else 
    {
        r_dif = dr - sr;
    }

    if (sc > dc)
    {
        c_dif = sc - dc;
    }
    else
    {
        c_dif = dc - sc;
    }

    if ((r_dif == 2 && c_dif == 1) || (r_dif == 1 && c_dif == 2))
    {
        return true;
    }

    return false;
}

bool is_queen_valid(char board[8][8], int sr, int sc, int dr, int dc)
{
    if (is_rook_valid(board, sr, sc, dr, dc) || is_bishop_valid(board, sr, sc, dr, dc))
    {
        return true;
    }
    else 
    {
        return false;
    }
}

bool is_king_valid(char board[8][8], int sr, int sc, int dr, int dc)
{
    int r_dif, c_dif;

    if (sr > dr)
    {
        r_dif = sr - dr;
    }
    else
    {
        r_dif = dr - sr;
    }

    if (sc > dc)
    {
        c_dif = sc - dc;
    }
    else
    {
        c_dif = dc - sc;
    }

    if (r_dif <= 1 && c_dif <= 1)
    {
        return true;
    }

    return false;

}



bool is_valid_move(char board[8][8], int sr, int sc, int dr, int dc, bool white)
{
    if (!is_inside(sr, sc) || !is_inside(dr, dc)) // fixed call
    {
        return false;
    }

    // if(board[dr][dc] != '.')
    // {
    //     return false;
    // }

    char target = board[dr][dc];

    if ((white && isWhitePiece(target)) || (!white && isBlackPiece(target)))
        return false;

    char p = board[sr][sc];

    if (p == 'p' || p == 'P')
    {
        return is_pawn_valid(board, sr, sc, dr, dc, isWhitePiece(p));
    }
    if (p == 'r' || p == 'R')
    {
        return is_rook_valid(board, sr, sc, dr, dc);
    }
    if (p == 'n' || p == 'N')
    {
        return is_knight_valid(board, sr, sc, dr, dc);
    }
    if (p == 'b' || p == 'B')
    {
        return is_bishop_valid(board, sr, sc, dr, dc);
    }
    if (p == 'q' || p == 'Q')
    {
        return is_queen_valid(board, sr, sc, dr, dc);
    }
    if (p == 'k' || p == 'K')
    {
        return is_king_valid(board, sr, sc, dr, dc);
    }

    return false;
}


void find_king(char board[8][8], bool white, int& r, int& c)
{
    char ch;

    if (white)
    {
        ch = 'k';
    }
    else
    {
        ch = 'K';
    }

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            if (board[i][j] == ch)
            {
                r = i;
                c = j;
            }
        }
    }
}

bool is_in_check(char board[8][8], bool white)
{
    int r, c;
    find_king(board, white, r, c);

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            if (board[i][j] == '.')
            {
                continue;
            }

            if (white && isBlackPiece(board[i][j]))
            {
                if (is_valid_move(board, i, j, r, c, false))
                {
                    cout << "King is in check ! " << endl;
                    return true;
                }
            }

            if (!white && isWhitePiece(board[i][j]))
            {
                if (is_valid_move(board, i, j, r, c, true))
                {
                    cout << "King is in check ! " << endl;
                    return true;
                }
            }
        }
    }
    return false;
}

bool hasAnyLegalMove(char board[8][8], bool white)
{
    for (int sr = 0; sr < 8; sr++)
        for (int sc = 0; sc < 8; sc++)
        {
            if (board[sr][sc] == '.')
                continue;

            if (white && !isWhitePiece(board[sr][sc]))
                continue;

            if (!white && !isBlackPiece(board[sr][sc]))
                continue;

            for (int dr = 0; dr < 8; dr++)
                for (int dc = 0; dc < 8; dc++)
                {
                    if (!is_valid_move(board, sr, sc, dr, dc, white))
                        continue;

                    char backup = board[dr][dc];
                    board[dr][dc] = board[sr][sc];
                    board[sr][sc] = '.';

                    bool safe = !is_in_check(board, white);

                    board[sr][sc] = board[dr][dc];
                    board[dr][dc] = backup;

                    if (safe)
                        return true;
                }
        }

    return false;
}

bool is_checkmate(char board[8][8], bool white)
{
    if (is_in_check(board, white) && !hasAnyLegalMove(board, white))
    {
        cout << "Checkmate ! " << endl;
        return true;
    }

    return false;
}

bool is_stalemate(char board[8][8], bool white)
{
    if (!is_in_check(board, white) && !hasAnyLegalMove(board, white))
    {
        cout << "Stalemate ! " << endl;
        cout << "Game DRAW ! " << endl;
        return true;
    }

    return false;
}

void pawn_promotion(char board[8][8], int r, int c)
{
    if (board[r][c] == 'p' && r == 0)
    {
        char ch;
        cout << "Promote pawn to (q r b n): ";
        cin >> ch;
        if (ch == 'q' || ch == 'r' || ch == 'b' || ch == 'n')
        {
            board[r][c] = ch;
        }
        else
        {
            board[r][c] = 'q';
        }
    }

    if (board[r][c] == 'P' && r == 7)
    {
        char ch;
        cout << "Promote pawn to (Q R B N): ";
        cin >> ch;
        if (ch == 'Q' || ch == 'R' || ch == 'B' || ch == 'N')
        {
            board[r][c] = ch;
        }
        else
        {
            board[r][c] = 'Q';
        }
    }
}

void show_available_move(char board[8][8], bool hint[8][8], int sr, int sc, bool white)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            hint[i][j] = false;
        }
    }

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
        {
            if (!is_valid_move(board, sr, sc, i, j, white))
            {
                continue;
            }

            char backup = board[i][j];
            board[i][j] = board[sr][sc];
            board[sr][sc] = '.';

            if (!is_in_check(board, white))
            {
                hint[i][j] = true;
            }

            board[sr][sc] = board[i][j];
            board[i][j] = backup;
        }
}

bool undo_move(char board[8][8])
{
    if (currentMove <= 1)
    {
        return false;
    }

    currentMove--;

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            board[i][j] = board_history[currentMove - 1][i][j];
        }
    }

    return true;
}

bool redo_move(char board[8][8])
{
    if (currentMove >= totalMoves)
    {
        return false;
    }

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            board[i][j] = board_history[currentMove][i][j];
        }
    }

    currentMove++;

    return true;
}

void save_board_state()
{
    if (totalMoves >= moves)
        return;

    for (int i = 0; i < s; i++)
    {
        for (int j = 0; j < s; j++)
        {
            board_history[totalMoves][i][j] = board[i][j];
        }
    }

    totalMoves++;
    currentMove = totalMoves;
}

void save_Game(char board[8][8], bool whiteTurn)
{
    ofstream fout("save.txt");
    fout << whiteTurn << endl;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
            fout << board[i][j] << ' ';
        fout << endl;
    }
    fout.close();
}

bool load_Game(char board[8][8], bool& whiteTurn)
{
    ifstream fin("save.txt");
    if (!fin) return false;

    fin >> whiteTurn;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            fin >> board[i][j];

    fin.close();
    return true;
}

struct AIMove
{
    int sr, sc, dr, dc;
};

int collect_ai_moves(char board[8][8], AIMove list[500])
{
    int moveIndex = 0;

    for (int r = 0; r < s; r++)
    {
        for (int c = 0; c < s; c++)
        {
            char piece = board[r][c];

            if (piece == '.')
                continue;

            if (!isBlackPiece(piece))
                continue;

            for (int nr = 0; nr < s; nr++)
            {
                for (int nc = 0; nc < s; nc++)
                {
                    if (!is_valid_move(board, r, c, nr, nc, false))
                        continue;

                    char oldTarget = board[nr][nc];

                    board[nr][nc] = board[r][c];
                    board[r][c] = '.';

                    if (!is_in_check(board, false))
                    {
                        list[moveIndex].sr = r;
                        list[moveIndex].sc = c;
                        list[moveIndex].dr = nr;
                        list[moveIndex].dc = nc;
                        moveIndex++;
                    }

                    board[r][c] = board[nr][nc];
                    board[nr][nc] = oldTarget;
                }
            }
        }
    }

    return moveIndex;
}

AIMove choose_ai_move(char board[8][8])
{
    AIMove possible[500];
    int totalMoves = collect_ai_moves(board, possible);

    // filhal koi b select nahi ki humne 
    AIMove selected;
    selected.sr = 0;
    selected.sc = 0;
    selected.dr = 0;
    selected.dc = 0;

    if (totalMoves == 0)
    {
        return selected;
    }

    for (int i = 0; i < totalMoves; i++)
    {
        int r = possible[i].dr;
        int c = possible[i].dc;

        if (board[r][c] != '.')
        {
            return possible[i];
        }
    }

    int index = rand() % totalMoves;
    return possible[index];
}

///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////

int main()
{
    char filename[] = "board.txt";

    bool hint[8][8];
    bool whiteTurn = true;
    int gameType;

    load_board(filename);

    header_invite();

    cout << "================ GAME MODE ================" << endl;
    cout << "1  Two Player Mode" << endl;
    cout << "2  Player vs Computer" << endl;
    cout << "===========================================" << endl;
    while (true)
    {
        cout << "Enter mode number: ";
        cin >> gameType;

        if (gameType == 1 || gameType == 2)
            break;

        cout << "Invalid mode ! Please enter 1 or 2 only" << endl;
    }

    system("cls");
    header_invite();

    setColor(14);
    if (gameType == 1)
        cout << "MODE SELECTED  TWO PLAYER HUMAN VS HUMAN" << endl;
    else
        cout << "MODE SELECTED  HUMAN VS COMPUTER AI" << endl;

    system("pause");
    system("cls");

    while (true)
    {
        system("pause");
        system("cls");

        for (int i = 0; i < s; i++)
        {
            for (int j = 0; j < s; j++)
            {
                hint[i][j] = false;
            }
        }

        displayBoard(board, hint, -1, -1);
        cout << endl;

        if (whiteTurn)
            setColor(10);
        else
            setColor(11);

        if (whiteTurn)
            cout << "TURN  WHITE PLAYER" << endl;
        else
        {
            if (gameType == 2)
                cout << "TURN  COMPUTER BLACK" << endl;
            else
                cout << "TURN  BLACK PLAYER" << endl;
        }
        setColor(7);

        cout << endl;
        cout << "------------- ACTION PANEL -------------" << endl;
        cout << "1  Make Move" << endl;
        cout << "2  Undo Previous Move" << endl;
        cout << "3  Redo Next Move" << endl;
        cout << "4  Save Current Game" << endl;
        cout << "5  Load Saved Game" << endl;

        cout << "0  Quit Game" << endl;
        cout << "----------------------------------------" << endl;

        int option;
        cout << "Choose action: ";
        cin >> option;

        if (option == 0)
            break;

        if (option == 2)
        {
            if (undo_move(board))
                whiteTurn = !whiteTurn;
            else{
                cout << "Undo Not available ! " << endl;
                system("pause");
            }
           continue;
        }
        if(option == 3)
        {
            if (redo_move(board))
                whiteTurn = !whiteTurn;
            else
            {
                cout << "Redo Not available ! " << endl;
                system("pause");
            }
            continue;
        }

        if (option == 4)
        {
            save_Game(board, whiteTurn);
            continue;
        }

        if (option == 5)
        {
            load_Game(board, whiteTurn);
            continue;
        }

        if (option != 1)
            continue;

        if (whiteTurn || gameType == 1)
        {
            int sr, sc, dr, dc;

            cout << "Select piece row col: ";
            cin >> sr >> sc;
            sr--;
            sc--;

            if (!is_inside(sr, sc))
            {
                cout << "Out of the box ! PLEASE TRY AGAIN ! " << endl;
                continue;
            }

            if (board[sr][sc] == '.')
            {
                cout << "Selected piece can't be empty ! PLEASE TRY AGAIN !" << endl;
                continue;
            }

            if (whiteTurn && !isWhitePiece(board[sr][sc]))
            {
                cout << "Can't move opponents piece ! TRY AGAIN !" << endl;
                continue;
            }

            if (!whiteTurn && gameType == 1 && !isBlackPiece(board[sr][sc]))
            {
                continue;
            }

            show_available_move(board, hint, sr, sc, whiteTurn);

            system("cls");
            displayBoard(board, hint, sr, sc);

            cout << "Select destination row col: ";
            cin >> dr >> dc;
            dr--;
            dc--;

            if (!is_inside(dr, dc))
            {
                cout << "Out of the box ! PLEASE TRY AGAIN ! " << endl;
                continue;
            }

            if (!hint[dr][dc])
            {
                cout << "Move not allowed ! TRY AGAIN ! " << endl;
                continue;
            }

            history[moveCount++] = { sr, sc, dr, dc, board[dr][dc] };

            board[dr][dc] = board[sr][sc];
            board[sr][sc] = '.';

            pawn_promotion(board, dr, dc);
            save_board_state();
        }
        else
        {
            AIMove aiMove = choose_ai_move(board);

            history[moveCount++] = { aiMove.sr, aiMove.sc, aiMove.dr, aiMove.dc, board[aiMove.dr][aiMove.dc] };

            board[aiMove.dr][aiMove.dc] = board[aiMove.sr][aiMove.sc];
            board[aiMove.sr][aiMove.sc] = '.';

            pawn_promotion(board, aiMove.dr, aiMove.dc);
            save_board_state();
        }

        if (is_checkmate(board, !whiteTurn))
        {
            system("cls");
            displayBoard(board, hint, -1, -1);
            cout << endl;
            cout << "=========== CHECKMATE ===========" << endl;
            cout << "GAME OVER" << endl;
            system("pause");
            break;
        }

        if (is_stalemate(board, !whiteTurn))
        {
            system("cls");
            displayBoard(board, hint, -1, -1);
            cout << endl;
            cout << "=========== STALEMATE ===========" << endl;
            cout << "MATCH DRAW" << endl;
            system("pause");
            break;
        }

        whiteTurn = !whiteTurn;
    }

    return 0;
}
