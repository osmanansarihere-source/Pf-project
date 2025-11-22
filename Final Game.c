#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LIVES 6

void printHangman(int lives)
{
    const char *stages[] = {
        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |  /|\\\n"
        "  |  / \\\n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |  /|\\\n"
        "  |  / \n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |  /|\\\n"
        "  |    \n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |  /|\n"
        "  |    \n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |   |\n"
        "  |    \n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |   O\n"
        "  |    \n"
        "  |    \n"
        "  |\n"
        "-----",

        "  -----\n"
        "  |   |\n"
        "  |    \n"
        "  |    \n"
        "  |    \n"
        "  |\n"
        "-----"
    };

    if (lives < 0) lives = 0;
    if (lives > 6) lives = 6;
    printf("\n%s\n", stages[lives]);
}

void capture_the_flag()
{
    int ctf_x, ctf_y;
    int ctf_count = 0;
    void ctf_movefunc(char arr[10][10], char move, int *x, int *y, int *count);
    void ctf_setupArray(char arr[10][10]);
    printf("\n===== CAPTURE THE FLAG =====\n");
    char arr[10][10];
    char move;
    ctf_setupArray(arr);
    arr[0][0]='P';
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%c ", arr[i][j]);
        }
        printf("\n");
    }

    while (1)
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if (arr[i][j]=='P')
                {
                    ctf_x=i;
                    ctf_y=j;
                }
            }
        }

        printf("Enter your move: ");
        if (scanf(" %c", &move) != 1) { int c; while ((c=getchar())!=EOF && c!='\n'); continue; }
        ctf_movefunc(arr, move, &ctf_x, &ctf_y, &ctf_count);

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                printf("%c ", arr[i][j]);
            }
            printf("\n");
        }

        if (arr[9][9]=='P')
        {
            printf("You won\n");
            printf("Your points are: %d\n", ctf_count);
            break;
        }
        printf("Your points are: %d\n", ctf_count);
    }
}

void ctf_setupArray(char arr[10][10])
{
    srand((unsigned)time(NULL));

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            arr[i][j] = '0';
        }
    }

    arr[9][9] = '2';

    int onesCount = 15;

    for (int k = 0; k < onesCount; k++)
    {
        int r = rand() % 10;
        int c = rand() % 10;

        if ((r == 9 && c == 9) || (r==0 && c==0))
        {
            k--;
            continue;
        }
        arr[r][c] = '1';
    }
}

void ctf_movefunc(char arr[10][10], char move, int *x, int *y, int *count)
{
    switch (move)
    {
        case 'w':
            if (*x!=0)
            {
                if(arr[*x-1][*y]=='1')
                {
                    (*count)++;
                }
                arr[*x-1][*y]='P';
                arr[*x][*y] = '0';
            }
            else
            {
                printf("Cant move up\n");
            }
            break;

        case 's':
            if (*x < 9)
            {
                if(arr[*x+1][*y]=='1')
                {
                    (*count)++;
                }
                arr[*x+1][*y]='P';
                arr[*x][*y] = '0';
            }
            else
            {
                printf("Cant move down\n");
            }
            break;

        case 'd':
            if (*y < 9)
            {
                if(arr[*x][*y+1]=='1')
                {
                    (*count)++;
                }
                arr[*x][*y+1]='P';
                arr[*x][*y] = '0';
            }
            else
            {
                printf("Cant move right\n");
            }
            break;

        case 'a':
            if (*y!=0)
            {
                if(arr[*x][*y-1]=='1')
                {
                    (*count)++;
                }
                arr[*x][*y-1]='P';
                arr[*x][*y] = '0';
            }
            else
            {
                printf("Cant move left\n");
            }
            break;
    }
}

/* Connect Four */
void connect_four()
{
    void func1(int x, int y, char board[6][7]);
    void func2(int x, int y, char board[6][7]);
    int verticle(char board[6][7]);
    int horizontal(char board[6][7]);
    int diagonalright(char board[6][7]);
    void print_board(char board[6][7]);
    int diagonalleft(char board[6][7]);
    printf("\n===== CONNECT FOUR =====\n");
    char board[6][7] = {
        {'X','X','X','X','X','X','X'},
        {'X','X','X','X','X','X','X'},
        {'X','X','X','X','X','X','X'},
        {'X','X','X','X','X','X','X'},
        {'X','X','X','X','X','X','X'},
        {'X','X','X','X','X','X','X'}
    };
    int x,y;
    while (1) {
        printf("Enter your position P1: ");
        if (scanf("%d%d", &x, &y) != 2) { int c; while ((c=getchar())!=EOF && c!='\n'); continue; }
        func1(x,y,board);
        print_board(board);
        printf("Enter your position P2: ");
        if (scanf("%d%d", &x, &y) != 2) { int c; while ((c=getchar())!=EOF && c!='\n'); continue; }
        func2(x,y,board);
        print_board(board);
        if (verticle(board) || horizontal(board) || diagonalright(board) || diagonalleft(board)) {
            break;
        }
    }
}

void print_board(char board[6][7]) {
    for (int r=0;r<6;r++) {
        for (int c=0;c<7;c++) {
            printf("%c",board[r][c]);
        }
        printf("\n");
    }
}
void func1(int x, int y, char board[6][7]) {
    if (x < 0 || x >= 6 || y < 0 || y >= 7) {
        printf("Invalid position\n");
        return;
    }
    if (board[x][y]=='L') {
        printf("Cell already occupied\n");
    }
    else
    board[x][y]='P';
}
void func2(int x, int y, char board[6][7]) {
    if (x < 0 || x >= 6 || y < 0 || y >= 7) {
        printf("Invalid position\n");
        return;
    }
    if (board[x][y]=='P') {
        printf("Cell already occupied\n");
    }
    else
    board[x][y]='L';
}
int verticle(char board[6][7]) {
    for (int c=0;c<7;c++) {
        for (int r=0;r<6-3;r++) {
            if (board[r][c]=='P'&&board[r+1][c]=='P'&&board[r+2][c]=='P'&&board[r+3][c]=='P') {
                printf("Player one won\n");
                return 1;
            }
        }
    } for (int c=0;c<7;c++) {
        for (int r=0;r<6-3;r++) {
            if (board[r][c]=='L'&&board[r+1][c]=='L'&&board[r+2][c]=='L'&&board[r+3][c]=='L') {
                printf("Player two won\n");
                return 1;
            }
        }
    }
    return 0;
}
int horizontal(char board[6][7]) {
    for (int r=0;r<6;r++) {
        for (int c=0;c<7-3;c++) {
            if (board[r][c]=='P'&&board[r][c+1]=='P'&&board[r][c+2]=='P'&&board[r][c+3]=='P') {
                printf("Player one won\n");
                return 1;
            }
        }
    } for (int r=0;r<6;r++) {
        for (int c=0;c<7-3;c++) {
            if (board[r][c]=='L'&&board[r][c+1]=='L'&&board[r][c+2]=='L'&&board[r][c+3]=='L') {
                printf("Player two won\n");
                return 1;
            }
        }
    }
    return 0;
}
int diagonalright(char board[6][7]) {
    for (int r=0;r<6-3;r++) {
        for (int c=0;c<7-3;c++) {
            if (board[r][c]=='P'&&board[r+1][c+1]=='P'&&board[r+2][c+2]=='P'&&board[r+3][c+3]=='P') {
                printf("Player one won\n");
                return 1;
            }
        }
    } for (int r=0;r<6-3;r++) {
        for (int c=0;c<7-3;c++) {
            if (board[r][c]=='L'&&board[r+1][c+1]=='L'&&board[r+2][c+2]=='L'&&board[r+3][c+3]=='L') {
                printf("Player two won\n");
                return 1;
            }
        }
    }
    return 0;
}
int diagonalleft(char board[6][7]) {
    for (int r=0;r<6-3;r++) {
        for (int c=3;c<7;c++) {
            if (board[r][c]=='P'&&board[r+1][c-1]=='P'&&board[r+2][c-2]=='P'&&board[r+3][c-3]=='P') {
                printf("Player one won\n");
                return 1;
            }
        }
    } for (int r=0;r<6-3;r++) {
        for (int c=3;c<7;c++) {
            if (board[r][c]=='L'&&board[r+1][c-1]=='L'&&board[r+2][c-2]=='L'&&board[r+3][c-3]=='L') {
                printf("Player two won\n");
                return 1;
            }
        }
    }
    return 0;
}

/* HangmanWordle */
void hw_hangman(int count3);
void hangman_wordle()
{
    char hw_word[10];
    char hw_final[6];
    int hw_count=0, hw_count2=0, hw_count3=0;
    printf("\n===== HANGMAN WORDLE =====\n");
    void hw_function(char *word);
    char* hw_getRandomWordFromFile();
    char *fileWord = hw_getRandomWordFromFile();

    if (fileWord != NULL) {
        strcpy(hw_word, fileWord);
    } else {
        strcpy(hw_word, "apple");
    }

    hw_function(hw_word);
}

char* hw_getRandomWordFromFile()
{
    static char list[1000][10];
    int total = 0;
    FILE *file = fopen("words.txt", "r");
    if (!file) {
        return NULL;
    }
    while (fscanf(file, "%9s", list[total]) != EOF) {
        total++;
        if (total >= 1000) break;
    }
    fclose(file);

    if (total == 0) {
        return NULL;
    }
    srand((unsigned)time(NULL) + 1);
    int index = rand() % total;
    return list[index];
}

void hw_function(char *word)
{
    char guess[20];
    char final[6];
    int count2 = 0;
    int count = 0;
    int count3 = 0;

    while (1)
    {
        printf("Enter word: ");
        if (!fgets(guess, sizeof(guess), stdin)) break;

        guess[strcspn(guess, "\n")] = 0;

        if (strlen(guess) != 5) {
            printf("Guess must be 5 letters.\n");
            continue;
        }

        count2 = 0;
        count = 0;
        printf("The letters in the word are: ");
        for (int i=0; i<5; i++) {
            for (int j=0; j<5; j++) {
                if (guess[i] == word[j]) {
                    printf("%c", guess[i]);
                }
                else {
                    continue;
                }
            }
        }
        printf("\n");
        for (int i = 0; i < 5; i++)
        {
            if (guess[i] == word[i])
            {
                final[i] = guess[i];
                count2++;
            }
            else
            {
                final[i] = '_';
                count++;
            }
        }

        final[5] = '\0';

        if (count2 == 5)
        {
            printf("you win\n");
            break;
        }

        if (count == 5)
        {
            count3++;
            hw_hangman(count3);
        }

        printf("%s\n", final);

        if (count3 == 6)
        {
            printf("Game over! Word was: %s\n", word);
            break;
        }
    }
}

void hw_hangman(int count3)
{
    const char *stages[] = {
        "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n"
    };

    if (count3 <= 6)
        printf("%s", stages[count3]);

    if (count3 == 6)
        printf("Failed\n");
}

void wordle_game()
{
    void guess_wordle(char *word);
    char wordlist[1000][50];
    int wordCount = 0;
    printf("\n===== WORDLE =====\n");
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Could not open file.\n");
        return;
    }

    while (fscanf(file, "%49s", wordlist[wordCount]) != EOF) {
        wordCount++;
        if (wordCount >= 1000) break;
    }
    fclose(file);

    if (wordCount == 0) {
        printf("No words loaded.\n");
        return;
    }

    srand((unsigned)time(NULL) + 2);
    int index = rand() % wordCount;
    guess_wordle(wordlist[index]);
}

void guess_wordle(char *word) {
    char check[10];
    char final[6];

    while (1) {
        printf("Enter your 5-letter guess: ");
        if (!fgets(check, sizeof(check), stdin)) break;

        check[strcspn(check, "\n")] = 0;

        if (strlen(check) != 5) {
            printf("Guess must be 5 letters.\n");
            continue;
        }

        int correct = 0;
        printf("The letters in the word are: ");
        for (int i=0; i<5; i++) {
            for (int j=0; j<5; j++) {
                if (check[i] == word[j]) {
                    printf("%c", check[i]);
                }
                else {
                    continue;
                }
            }
        }
        printf("\n");
        for (int i = 0; i < 5; i++) {
            if (check[i] == word[i]) {
                final[i] = check[i];
                correct++;
            } else {
                final[i] = '_';
            }
        }

        final[5] = '\0';

        printf("Result: %s\n", final);

        if (correct == 5) {
            printf("You guessed it!\n");
            break;
        }
    }
}

/* Simple Hangman (integrated from provided standalone Hangman) */
void simple_hangman()
{
    printf("\n===== HANGMAN GAME =====\n");

    char words[][20] = {"audio", "apple", "chair", "table", "house", "stick", "mouse", "water"};
    int wordCount = sizeof(words) / sizeof(words[0]);
    srand((unsigned)time(NULL));
    char *word = words[rand() % wordCount];
    int length = strlen(word);

    char guess[20];
    char used[50] = "";
    int lives = MAX_LIVES;
    int correct = 0;
    for (int i = 0; i < length; i++)
        guess[i] = '_';
    guess[length] = '\0';
    while (lives > 0) {
        printHangman(lives);
        printf("\nWord: %s", guess);
        printf("\nUsed letters: %s", used);
        printf("\nLives left: %d", lives);
        printf("\n\nEnter a letter: ");
        char letter;
        if (scanf(" %c", &letter) != 1) { int c; while ((c=getchar())!=EOF && c!='\n'); continue; }
        int len = strlen(used);
        used[len] = letter;
        used[len + 1] = ' ';
        used[len + 2] = '\0';

        int hit = 0;
        for (int i = 0; i < length; i++) {
            if (word[i] == letter && guess[i] == '_') {
                guess[i] = letter;
                correct++;
                hit = 1;
            }
        }
        if (!hit) {
            lives--;
            printf("\nWrong guess!\n");
        } else {
            printf("\nCorrect!\n");
        }

        if (correct == length) {
            printf("\nYou WIN! The word was: %s\n", word);
            break;
        }
    }
    if (lives == 0) {
        printHangman(0);
        printf("\nYou LOST! The word was: %s\n", word);
    }
}

int main()
{
    while (1) {
        printf("\n1) Capture the flag\n2) Connect Four\n3) HangmanWordle\n4) Wordle\n5) Simple Hangman\n6) Exit\n");
        printf("Choose a game: ");
        int choice;
        if (scanf("%d", &choice) != 1) { int c; while ((c=getchar())!=EOF && c!='\n'); continue; }
        int c;
        while ((c=getchar())!=EOF && c!='\n');
        if (choice == 1) capture_the_flag();
        else if (choice == 2) connect_four();
        else if (choice == 3) hangman_wordle();
        else if (choice == 4) wordle_game();
        else if (choice == 5) simple_hangman();
        else if (choice == 6) break;
        else printf("Invalid choice\n");
    }
    return 0;
}
