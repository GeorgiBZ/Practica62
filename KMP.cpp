#include<iostream>
#include<string>
#include<vector>

using namespace std;

vector<int> prefic_fuction(string s){
    int len = s.length();
    vector<int> p = vector<int>(len, 0);
    
    int i = 1;
    int j = 0;
    while(i < len){

        if (s[i] == s[j]){
            p[i] = j + 1;
            i++;
            j++;

        }else{

            if (j == 0){
                p[i] = 0;
                i++;
            }else{
                j = p[j - 1];
            }
        }
    }

    return p;
}

vector<int> KMPsearch(string s, string subs){
    vector<int> p = prefic_fuction(subs);
    vector<int> ind;
    int i = 0;
    int j = 0;
    int n = s.length();
    int m = subs.length();


    while (i < n){



        if (s[i] == subs[j]){

            i++;
            j++;
            if (j == m){
                ind.push_back(i - m);
            }
        }else{

            if (j > 0){
                j = p[j - 1];
            }else{
                i++;
            }
        }


    }
    
    return ind;
}

int KMPcount(string s){
    string subs = "";

    for(char c : s){
        if((c != ',') && (c != ' ')){
            subs += c;
        }else{
            if (!subs.empty()){
                break;
            }
        }
    }

    return KMPsearch(s, subs).size();

}