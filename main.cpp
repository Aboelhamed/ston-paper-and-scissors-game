#include <iostream>
#include <cmath>
#include <ctime>

using namespace std;

enum enChoies { ston = 1, paper, scissors };

enum enWinner { player1 = 1, computer, draw };

struct stRoundInfo
{
    short numberOfRound = 0;
    enChoies player1;
    enChoies computer;
    enWinner winnerName;
};

struct stGameResult
{
    short gameRounds;
    short Player1WonTimes;
    short computerWonTimes;
    short DrawTimes;
};

int readPositiveNumber(int from, int to)
{
    int number;
    do
    {
        cin >> number;
    } while (number > to || number < from);
    return number;
}

int choiesRandomNumber(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

enChoies getComputerChoies()
{
    return (enChoies)choiesRandomNumber(1, 3);
}

enChoies getPlayerChoice()
{
    cout << "Your Choies: [1]ston, [2]paper, [3]scissors ? ";
    return (enChoies)readPositiveNumber(1, 3);
}


enWinner calculateWinner(enChoies player1, enChoies computer)
{
    if (player1 == computer)
    {
        return enWinner::draw;
    }

    switch (player1)
    {
    case enChoies::paper:
        return (computer == enChoies::scissors) ? enWinner::computer : enWinner::player1;
        break;
    case enChoies::scissors:
        return (computer == enChoies::ston) ? enWinner::computer : enWinner::player1;
        break;
    case enChoies::ston:
        return (computer == enChoies::paper) ? enWinner::computer : enWinner::player1;
        break;
    default:
        break;
    }
}

string stringOfChoies(enChoies choies)
{
    string arr[3] = { "ston", "paper" ,"scissors" };
    return arr[choies - 1];
}

string stringOfWinners(enWinner number)
{
    string arr[3] = { "Player1", "Computer" ,"Draw" };
    return arr[number - 1];
}

int manyOfRounds()
{
    cout << "How many rounds 1 to 10 ? ";
    return readPositiveNumber(1, 10);
}

enWinner printRoundResult(int count)
{
    stRoundInfo roundInfo;
    roundInfo.numberOfRound = count;
    cout << "Round [" << roundInfo.numberOfRound << "] Begins:\n";
    roundInfo.player1 = getPlayerChoice();
    roundInfo.computer = getComputerChoies();
    roundInfo.winnerName = calculateWinner(roundInfo.player1, roundInfo.computer);
    cout << "__________________ Round[" << roundInfo.numberOfRound << "] __________________\n";
    cout << "Player1  Choies: " << stringOfChoies(roundInfo.player1) << endl;
    cout << "Computer Choies: " << stringOfChoies(roundInfo.computer) << endl;
    cout << "Round Winner   : ";
    cout << stringOfWinners(roundInfo.winnerName);
    cout << "\n______________________________________________\n\n";
    return roundInfo.winnerName;
}

enWinner finalWinner(stGameResult gameResult)
{
    if (gameResult.Player1WonTimes > gameResult.computerWonTimes)
        return enWinner::player1;
    else if (gameResult.Player1WonTimes < gameResult.computerWonTimes)
        return enWinner::computer;
    else
        return enWinner::draw;
}

void gameOver(stGameResult gameResult)
{
    cout << "\n\t\t___________________________________________________\n";
    cout << "\t\t\t\t ⭐⭐⭐Game Over⭐⭐⭐ \n";
    cout << "\t\t___________________________________________________\n";
    cout << "\t\t__________________ [Game Results] _________________\n";
    cout << "\t\tGame Rounds          : " << gameResult.gameRounds << endl;
    cout << "\t\tPlayer1 won times    : " << gameResult.Player1WonTimes << endl;
    cout << "\t\tComputer won times   : " << gameResult.computerWonTimes << endl;
    cout << "\t\tDraw times           : " << gameResult.DrawTimes << endl;
    cout << "\t\tFinal Winner         : " << stringOfWinners(finalWinner(gameResult)) << "🎉";
}

stGameResult Game()
{
    stGameResult gameResult = { 0 };
    enWinner winner;
    gameResult.gameRounds = manyOfRounds();
    for (int i = 1; i <= gameResult.gameRounds; i++)
    {
        winner = printRoundResult(i);
        switch (winner)
        {
        case enWinner::player1:
            gameResult.Player1WonTimes++;
            break;
        case enWinner::computer:
            gameResult.computerWonTimes++;
            break;
        case enWinner::draw:
            gameResult.DrawTimes++;
            break;
        default:
            break;
        }
    }
    return gameResult;
}
void startGame()
{
    stGameResult gameResult;
    char ch;
    do {
        gameResult = Game();
        gameOver(gameResult);
        cout << "\nDo you want to play again? (y)yes (n)no? ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    return;
}
int main()
{
    srand((unsigned)time(NULL));
    startGame();
    return 0;
}