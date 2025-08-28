#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include<random>
#include<set>

#include "Rabin_Karp_Algorithm.cpp"

using namespace std;

ostream& operator<<(ostream& stream, vector<int>& massiv){
    for (int i = 0; i < massiv.size(); i++){
        stream << "\t" << massiv[i];
    }
    return stream;
}

string get_s(string Path){
    ifstream f(Path);
    string s = "", s1;
    while(getline(f, s1)){
        s += s1;
    }
    f.close();
    return s;

}

int main(){

    string s = get_s("Task2/5129.txt");
    set<string> subs{"you", "all"};
    int m = 3;
    vector<int>ind;
    cout << s << endl;

    ind = RabinKarp(s, subs, m);
    
    cout << ind << endl;
    for (int i: ind){
        cout << s.substr(i, m) << endl;
    }


    


    return 0;
}