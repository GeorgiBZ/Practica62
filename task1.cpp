#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<vector>

#include "KMP.cpp"

using namespace std;

int count(string s){
    string pattern = "";
    string word = "";
    int count = 0;

    for(char c : s){
        if((c != ',') && (c != ' ')){
            pattern += c;
        }else{
            if (!pattern.empty()){
                break;
            }
        }
    }


    

    for(char c : s){
        if((c != ',') && (c != ' ')){
            word += c;
        }else{
            if (!word.empty()){
                if (word == pattern){
                    count++;
                    word.clear();
                }else{
                    word.clear();
                }
            }

        }
    }


    return count;
}

string  get_s(int j){
    ifstream f("Task1/text.txt");

    string s;
    int i = 0;
    while (getline(f, s)){
        i++;
        if (i == j){
            f.close();
            return s;
        }
    }
    f.close();
    return "";
}

ostream& operator<<(ostream& stream, vector<int>& massiv){
    for (int i = 0; i < massiv.size(); i++){
        stream << "\t" << massiv[i];
    }
    return stream;
}


int main(){
    string s = get_s(1);
    int c1;
    int c2;


    c1 = count(s);
    c2 = KMPcount(s);

    cout << c1 << endl;
    cout << c2 << endl;

    return 0;
}