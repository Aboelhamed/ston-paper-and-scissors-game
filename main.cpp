#include <iostream>
#include <cmath>
#include <ctime>

using namespace std;

enum enChoice { stone = 1, paper, scissors };

enum enWinner { player = 1, computer, draw };

struct stRoundInfo
{
    short numberOfRound = 0;
    enChoice player;
    enChoice computer;
    enWinner winnerName;
};

struct stGameResult
{
    short gameRounds;
    short playerWonTimes;
    short computerWonTimes;
    short drawTimes;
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

int ChoiceRandomNumber(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

enChoice getComputerChoice()
{
    return (enChoice)ChoiceRandomNumber(1, 3);
}

enChoice getPlayerChoice()
{
    cout << "Your Choice: [1]stone, [2]paper, [3]scissors ? ";
    return (enChoice)readPositiveNumber(1, 3);
}

enWinner calculateWinner(enChoice player, enChoice computer)
{
    if (player == computer)
    {
        return enWinner::draw;
    }

    switch (player)
    {
    case enChoice::paper:
        return (computer == enChoice::scissors) ? enWinner::computer : enWinner::player;
        break;
    case enChoice::scissors:
        return (computer == enChoice::stone) ? enWinner::computer : enWinner::player;
        break;
    case enChoice::stone:
        return (computer == enChoice::paper) ? enWinner::computer : enWinner::player;
        break;
    default:
        break;
    }
}

string stringOfChoice(enChoice Choice)
{
    string arr[3] = { "stone", "paper" ,"scissors" };
    return arr[Choice - 1];
}

string stringOfWinners(enWinner number)
{
    string arr[3] = { "player", "Computer" ,"Draw" };
    return arr[number - 1];
}

int manyOfRounds()
{
    cout << "How many rounds 1 to 10 ? ";
    return readPositiveNumber(1, 10);
}

stRoundInfo readRoundResult()
{
    stRoundInfo roundInfo;
    roundInfo.player = getPlayerChoice();
    roundInfo.computer = getComputerChoice();
    roundInfo.winnerName = calculateWinner(roundInfo.player, roundInfo.computer);

    return roundInfo;
}

enWinner finalWinner(stGameResult gameResult)
{
    if (gameResult.playerWonTimes > gameResult.computerWonTimes)
        return enWinner::player;
    else if (gameResult.playerWonTimes < gameResult.computerWonTimes)
        return enWinner::computer;
    else
        return enWinner::draw;
}

enWinner printRoundResult(stRoundInfo roundInfo, int count)
{
    roundInfo.numberOfRound = count;
    cout << "Round [" << roundInfo.numberOfRound << "] Begins:\n";

    cout << "__________________ Round[" << roundInfo.numberOfRound << "] __________________\n";
    cout << "Player   Choice : " << stringOfChoice(roundInfo.player) << endl;
    cout << "Computer Choice : " << stringOfChoice(roundInfo.computer) << endl;
    cout << "Round Winner    : ";
    cout << stringOfWinners(roundInfo.winnerName);
    cout << "\n______________________________________________\n\n";
    return roundInfo.winnerName;
}

stGameResult Game()
{
    stGameResult gameResult = { 0 };
    enWinner winner;
    stRoundInfo roundInfo;
    gameResult.gameRounds = manyOfRounds();
    for (int i = 1; i <= gameResult.gameRounds; i++)
    {
        roundInfo = readRoundResult();
        winner = printRoundResult(roundInfo, i);
        switch (winner)
        {
        case enWinner::player:
            gameResult.playerWonTimes++;
            break;
        case enWinner::computer:
            gameResult.computerWonTimes++;
            break;
        case enWinner::draw:
            gameResult.drawTimes++;
            break;
        default:
            break;
        }
    }
    return gameResult;
}

void gameOver(stGameResult gameResult)
{
    cout << "\n\t\t___________________________________________________\n";
    cout << "\t\t\t\t ⭐⭐⭐Game Over⭐⭐⭐ \n";
    cout << "\t\t___________________________________________________\n";
    cout << "\t\t__________________ [Game Results] _________________\n";
    cout << "\t\tGame Rounds          : " << gameResult.gameRounds << endl;
    cout << "\t\tPlayer won times     : " << gameResult.playerWonTimes << endl;
    cout << "\t\tComputer won times   : " << gameResult.computerWonTimes << endl;
    cout << "\t\tDraw times           : " << gameResult.drawTimes << endl;
    cout << "\t\tFinal Winner         : " << stringOfWinners(finalWinner(gameResult)) << "🎉";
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