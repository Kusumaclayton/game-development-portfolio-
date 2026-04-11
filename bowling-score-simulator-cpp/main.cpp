#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Bowling {
private:
    int Max, frames=10, rolls;
    int random;
    string* Names;
    int* Total;
    int** Bonus;
    int*** Scores;
    
public:
    Bowling(int max, string names[]):Max(max) {
        srand(time(0));
        Scores = new int**[Max];
        Bonus = new int*[Max];
        Names = new string[Max];
        Total = new int[Max];
        for(int i=0; i<Max; i++) {
            Names[i] = names[i];
        }
    }

    ~Bowling() {
        for(int g=0; g<Max; g++){
            for(int h=0; h<frames; h++){
                delete[] Scores[g][h];
            }
            delete[] Scores[g];
            delete[] Bonus[g];
        }
        delete[] Scores;
        delete[] Bonus;
        delete[] Names;
        delete[] Total;
    }

    void PlayingandSavingScores() {
        cout<<"\n     #  GAME START  #    "<<endl<<endl;
        for(int i = 0; i < Max; i++) {
            Scores[i] = new int*[frames];
        }
        for(int j = 0; j < frames; j++) {
            for(int i = 0; i < Max; i++) {
                rolls = 2;
                cout<<"...........................\n..........................."<<endl<<endl;
                cout<<" It's "<<Names[i]<<"'s turn!"<<endl<<endl;
                Scores[i][j] = new int[rolls];
                for(int k =0; k<rolls; k++) {
                    if(j==frames-1 && rolls >2){
                        cout<<"----- BONUS ROLL "<<k-1<<" -----"<<endl;
                    }
                    else{
                        cout<<" Frame : "<<j+1<<"; Roll : "<<k+1<<endl;
                    }
                    if(k<rolls-1 || (k==rolls-1 && Scores[i][j][k-1] !=10) || (j==frames-1 && rolls==4)){
                        cout<<" Roll the Ball..."<<endl;
                        if(k==rolls-1){
                            cout<<"Enter the number: ";
                            cin>>random;
                            // Apply restriction only if not 10th frame bonus
                            if(!(j == frames-1 && rolls > 2)) {
                                while(!(random <= 10 - Scores[i][j][k-1])){
                                    cout<<"Check you input and enter again: ";
                                    cin>>random;
                                }
                            }
                        }
                        else{
                            cout<<"Enter the number: ";
                            cin>>random;
                        }
                        Scores[i][j][k] = random;
                    }
                    else if(k==rolls-1 && Scores[i][j][k-1] ==10){
                        if(!(j==frames-1)){
                            random = 0;
                            Scores[i][j][k] = random;
                            cout<<" Skipping, because the previous roll was a STRIKE!!"<<endl<<endl;
                            break;
                        }
                        else if(j==frames-1 && Scores[i][j][k-1] ==10 && k<4){
                            random = 0;
                            Scores[i][j][k] = random;
                            cout<<" Skipping, because the previous roll was a STRIKE!!"<<endl<<endl;
                            rolls+=2;
                            continue;
                        }
                    }
                    if(Scores[i][j][k] ==10){
                        cout<<" You've knocked "<<random<<" pins!"<<endl<<" ******* STRIKE *******"<<endl<<endl;
                    }
                    else if(k==rolls-1 && (Scores[i][j][k-1] + Scores[i][j][k] ==10)){
                        if(j!=frames-1){
                            cout<<" You've knocked "<<random<<" pins!"<<endl<<" ******* SPARE *******"<<endl<<endl;
                        }
                        else if(j==frames-1 && k<2) {
                            cout<<" You've knocked "<<random<<" pins!"<<endl<<" ******* SPARE *******"<<endl<<endl;
                            rolls+=1;
                            continue;
                        }
                        else if(j==frames-1 && k>=2) {
                            cout<<" You've knocked "<<random<<" pins!"<<endl<<endl;
                        }
                    }
                    else{
                        cout<<" You've knocked "<<random<<" pins!"<<endl<<endl;
                    }
                }
            }
        }

        cout<<"     !!! GAME OVER !!!    "<<endl<<endl;
    }

void CalculateBonus() {
    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~\n~~~~~~~~~~~~~~~~~~~~~~~~~~~\n~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl<<endl;
    cout<< " Scores "<<endl<<endl;
    for(int l = 0; l < Max; l++) {
        cout<<" "<<Names[l]<<"'s Score :: "<<endl;
        Bonus[l] = new int[frames];
        for(int m = 0; m < frames; m++) {
            int score = 0;
            // STRIKE
            if(Scores[l][m][0] == 10) {
                score = 10;
                if(m < frames - 1) {
                    if(Scores[l][m+1][0] == 10 && m < frames - 2) {
                        score += 10 + Scores[l][m+2][0];
                    }
                    else {
                        score += Scores[l][m+1][0] + Scores[l][m+1][1];
                    }
                }
                else {
                    score += Scores[l][m][2] + Scores[l][m][3];
                }
            }
            //SPARE
            else if(Scores[l][m][0] + Scores[l][m][1] == 10) {
                score = 10;
                if(m < frames - 1) {
                    score += Scores[l][m+1][0];
                }
                else {
                    score += Scores[l][m][2];
                }
            }
            else {
                score = Scores[l][m][0] + Scores[l][m][1];
            }
            Bonus[l][m] = score;
            cout<<"     Frame : "<<m+1<<" --> "<<Bonus[l][m]<<endl;
        }
        cout<<endl<<endl;
    }
}

void TotalScore(){
    cout<<" Total Score \n--------------"<<endl<<endl;
    for(int o=0;o<Max;o++){
        cout<<" "<<Names[o]<<"'s Total Score : ";
        Total[o]=0;
        for(int p=0;p<frames;p++){
            Total[o]+=Bonus[o][p];
        }
        cout<<Total[o]<<endl<<endl;
    }
}

    void Begin() {
        PlayingandSavingScores();
        CalculateBonus();
        TotalScore();
    }
};

int main()
{
    int NoPlayers;
    cout<<"Enter the number of Players: ";
    cin>>NoPlayers;
    string Names[NoPlayers];
    for(int i=0; i<NoPlayers; i++){
        cout<<"Enter the Name of Player - "<<i+1<<": ";
        cin>>Names[i];
    }
    Bowling game1(NoPlayers,Names);
    game1.Begin();
    return 0;
}