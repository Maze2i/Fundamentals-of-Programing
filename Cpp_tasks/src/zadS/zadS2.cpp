#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

#define MAXR 500
#define MAXC 15

using namespace std;

string wholeFile[MAXR][MAXC];
int col,row;
char justing[MAXC];
int colSize[MAXC];

void readFile(const string& fileName){
    ifstream input_csv(fileName);
    string line;
    while(getline(input_csv,line)){
        if(line.back()=='\r') line.pop_back();
        if(line.empty()) continue;
        col = 0;
        istringstream ss(line);
        string content;
        while(getline(ss,content,';')){
            wholeFile[row][col++]=content;
        }
        row++;
    }
}

void determineFormat(const string& format){
    for(int i=0;i<col;i++){
        justing[i] = 'l';
        colSize[i] = 10;
    }
    if(format != "default"){
        int whichCol,theSize;
        char theType,pointless;
        istringstream ss(format);
        while(ss>>whichCol>>pointless>>theType>>theSize){
            ss.ignore(1,',');
            justing[whichCol-1] = theType;
            colSize[whichCol-1] = theSize;
        }
    }
    for(int c=0;c<col;c++){
        int curr;
        for(int r=0;r<row;r++){
            curr = wholeFile[r][c].size()+1;
            if(colSize[c]<curr) colSize[c] = curr;
        }
    }
}

void displayFormated(ofstream& FileOutput,int r,int c){
    char theType = justing[c];
    if(theType == 'l') FileOutput<<left<<std::setw(colSize[c])<<wholeFile[r][c];
    if(theType == 'r') FileOutput<<right<<std::setw(colSize[c])<<wholeFile[r][c];
    if(theType == 'c'){
        int theSize = colSize[c]-wholeFile[r][c].size();
        int toLeft = theSize/2;
        int toRight = theSize-toLeft;
        FileOutput<<setw(toLeft)<<""<<wholeFile[r][c]<<setw(toRight)<<"";
    }
}

void displayFile(const string& output){
    ofstream FileOutput(output);
    for(int c=0;c<col;c++){
        displayFormated(FileOutput,0,c);
    }
    int rowLen = 0;
    for(int i=0;i<col;i++) rowLen+=colSize[i];
    FileOutput<<'\n'<<string(rowLen,'-')<<'\n';
    for(int r=1;r<row;r++){
        for(int c=0;c<col;c++){
            displayFormated(FileOutput,r,c);
        }
        FileOutput<<'\n';
    }
}

int main(int argc,char* argv[]){

    readFile(argv[1]);
    determineFormat(argv[3]);
    displayFile(argv[2]);
    return 0;
}