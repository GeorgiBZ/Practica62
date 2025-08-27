#include<iostream>
#include<string>
#include<random>
#include<set>
#include <utility>

using namespace std;

struct rks
{
    private:
        unsigned long long b;
        unsigned long long Q;
        int m;
    

    public:
        rks(int m, int n){
            Q = pow(2, n) - 1;
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dist(0,Q-1);

            b = dist(gen);

            this->m = m;
            /*
            cout <<"Q = " << Q << "\t";
            cout <<"b = " << b << "\t";
            cout <<"m = " << m << endl;
            */
        }

        rks(int m){
            b = 2;
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dist(0,1000000);

            Q = dist(gen);

            this->m = m;

            /*
            cout <<"Q = " << Q << "\t";
            cout <<"b = " << b << "\t";
            cout <<"m = " << m << endl;
            */
        }

        unsigned long long hash(string s){
            unsigned long long H = 0;

            for (int i = 1; i <= m; i++){
                H += s[i-1] * pow(b, m - i);
            }
            
            H = H % Q;
            
            //cout <<"s = " << s << "\t";
            //cout << "H = " << H << endl;
            
            return H;
        }

        unsigned long long hash(unsigned long long Hp, char Cp, char Cn){
            unsigned long long H = 0;

            H = ((Hp - Cp * pow(b, m-1)) * b + Cn);

            
            H = H % Q;
            /*
            cout << "Hp = " << Hp << endl;
            cout <<"Cp = " << Cp << endl;
            cout <<"Cn = " << Cn << endl;
            cout << "H = " << H << endl;
            */
            return H;
        }
        
};

string get_s(vector<pair <string, unsigned long long>> p, unsigned long long hs){
    for (pair <string, unsigned long long> s: p){
        if (s.second == hs){
            return s.first;
        }
    }
    return "";
}

vector<int> RabinKarp(string s, set<string> subs, int m){
    vector<int> ind;
    set<unsigned long long> hsubs;
    rks h = rks(m, 16);
    unsigned long long hs;
    int n = s.length();
    vector<pair <string, unsigned long long>> p;

    for (string c: subs){
        hs = h.hash(c);
        hsubs.insert(hs);
        p.push_back(make_pair(c, hs));
    }

    

    for (int i = 0; i < (n - m + 1); i++){
        hs = h.hash(s.substr(i, m));

        if (hsubs.count(hs)){
            if (s.substr(i, m) == get_s(p, hs)){
                ind.push_back(i);
            }
        }
        
    }

    return ind;
}
