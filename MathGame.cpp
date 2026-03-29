#include <iostream>   
#include <cstdlib>    
#include <ctime>      
using namespace std;  


enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };


enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };


int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}


string GetOpTypeSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "x";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}


enOperationType GetRandomOperationType()
{
    return (enOperationType)RandomNumber(1, 4);
}


string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","Medium","Hard","Mixed" };
    return arrQuestionLevelText[QuestionLevel - 1];
}


void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F"); 
    else
    {
        system("color 4F"); 
        cout << "\a"; 
    }
}


int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mult:
        return Number1 * Number2;
    case enOperationType::Div:
        return (Number2 != 0) ? (Number1 / Number2) : 0;  
    default:
        return Number1 + Number2;
    }
}


struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};


struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};


stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OpType)
{
    stQuestion Question;

    if (QuestionLevel == enQuestionsLevel::Mix)
        QuestionLevel = (enQuestionsLevel)RandomNumber(1, 3);

    if (OpType == enOperationType::MixOp)
        OpType = GetRandomOperationType();

    Question.OperationType = OpType;

    switch (QuestionLevel)
    {
    case enQuestionsLevel::EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        break;
    case enQuestionsLevel::MedLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);
        break;
    case enQuestionsLevel::HardLevel:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);
        break;
    }

    Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
    Question.QuestionLevel = QuestionLevel;

    return Question;
}

void PrintTheQuestion(stQuizz& Quizz, short QuestionNumber)
{
    cout << "\n";
    cout << "\nQuestion [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << " ";
    cout << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OperationType) << " ";
    cout << Quizz.QuestionList[QuestionNumber].Number2 << " = ";

    
}
int ReadQuestionAnswer()
{
    int Answer = 0;
    cin >> Answer;
    return Answer;
}
void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        
        cout << " Worng Answer !\n";
        cout << " The right answer is : " << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        Quizz.NumberOfWrongAnswers++;
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        cout <<" Correct Answer: " << endl;
        Quizz.NumberOfRightAnswers++;
    }
    cout << endl;

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}
void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);

        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(Quizz, QuestionNumber);
        
    }

    Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}

short ReadHowManyQuestions()
{
    short NumberOfQuestions = 1;
    do
    {
        cout << " How Many Questions do you want to answer ? \n";
        cin >> NumberOfQuestions;
    } while (NumberOfQuestions < 1 || NumberOfQuestions>10);
    return NumberOfQuestions;
}
enQuestionsLevel ReadQuestionsLevel()
{
    short QuestionLevel = 0;
    do
    {
        cout << " Enter Question Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? \n";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel>4);
    return (enQuestionsLevel)QuestionLevel;
}
enOperationType ReadOpType()
{
    short OpType = 0;
    do
    {
        cout << " Enter Operation Type [1] ADD, [2] SUB, [3] MUL, [4] DIV, [5] MIX ? \n";
        cin >> OpType;
    } while (OpType < 1 || OpType>5);
    return (enOperationType)OpType;
}
void GeneraeQuizzQuestions(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        Quizz.QuestionList[QuestionNumber] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}
string GetFinalResultsText(bool Pass)
{
    if (Pass)
        return " PASS ";
    else
        return " FAIL ";

}
string GetQuestionLevelTet(enQuestionsLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","Med","Hard","Mix" };
    return arrQuestionLevelText[QuestionLevel - 1];
}
void PrintQuizzResult(stQuizz Quizz)
{
    cout << "\n";
    cout << "----------------------------\n";
    cout << " Final Result is " << GetFinalResultsText(Quizz.isPass);
    cout << "\n----------------------------\n";

    cout << " Number of Questions     :" << Quizz.NumberOfQuestions << endl;
    cout << " Question Level          :" << GetQuestionLevelTet(Quizz.QuestionsLevel) << endl;
    cout << " OpType                  :" << GetOpTypeSymbol(Quizz.OpType) << endl;
    cout << " Number of Right Answers :" << Quizz.NumberOfRightAnswers << endl;
    cout << " Number of Wrong Answers :" << Quizz.NumberOfWrongAnswers << endl;
}
void PlayMathGame()
{
    stQuizz Quizz;
    Quizz.NumberOfQuestions = ReadHowManyQuestions();
    Quizz.QuestionsLevel = ReadQuestionsLevel();
    Quizz.OpType = ReadOpType();

    
    GeneraeQuizzQuestions(Quizz);
    AskAndCorrectQuestionListAnswers(Quizz);

    PrintQuizzResult(Quizz);
}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ResetScreen();
        PlayMathGame();
        cout << "\n Do you want to play again ? Y/N";
        cin >> PlayAgain;

    } while (PlayAgain=='Y'||PlayAgain=='y');
}
int main()
{
    srand((unsigned)time(NULL));  
    StartGame();
    return 0;  
}