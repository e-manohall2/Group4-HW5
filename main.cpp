#include <random>
#include <iostream>
#include <assert.h>

using std::endl;
using std::cout;

int getRand(){
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> dist1000(1, 1000);
    return dist1000(rng);
}
bool AronHit(int num){
    return num<=333;
}
bool BobHit(int num){
    return num<=500;
}
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive){
    int count = A_alive+B_alive+C_alive;
    return count>=2;
};
/* Input: A_alive indicates whether Aaron is alive */ 
/*        
B_alive indicates whether Bob is alive */ 
/*        
C_alive indicates whether Charlie is alive */ 
/* Return: true if at least two are alive */  
/*         
otherwise return false */ 
void Aaron_shoots1(bool& B_alive, bool& C_alive){
    int val = getRand();
    if(AronHit(val)){
        if(C_alive){
            C_alive=false;
        }
        else{
            B_alive=false;
        }
    }
}; 
/* Strategy 1: Use call by reference 
* Input: B_alive indicates whether Bob alive or dead  
*     C_alive indicates whether Charlie is alive or dead  
* Return: Change B_alive into false if Bob is killed.   
*       
*/ 
  //Change C_alive into false if Charlie is killed.  
void Bob_shoots(bool& A_alive, bool& C_alive){
    int val = getRand();
    if(BobHit(val)){
        if(C_alive){
            C_alive=false;
        }
        else{
            A_alive=false;
        }
    }
};
/* Call by reference 
* Input: A_alive indicates if Aaron is alive or dead  
*     C_alive indicates whether Charlie is alive or dead  
* Return: Change A_alive into false if Aaron is killed.   
*       
*/ 
//Change C_alive into false if Charlie is killed.  
void Charlie_shoots(bool& A_alive, bool& B_alive){
    if(B_alive){
        B_alive=false;
    }
    else{
        A_alive=false;
    }
};
/* Call by reference 
* Input: A_alive indicates if Aaron is alive or dead  
*     
B_alive indicates whether Bob is alive or dead  
* Return: Change A_alive into false if Aaron is killed.   
*         Change B_alive into false if Bob is killed.  
*/ 
void Aaron_shoots2(bool& B_alive, bool& C_alive){
    if(B_alive!=C_alive){ //checks if one is dead aka if program is on second loop
        int val = getRand();
        if(AronHit(val)){
            if(C_alive){
                C_alive=false;
            }
            else{
                B_alive=false;
            }
        }
    }
};
/* Strategy 2: Use call by reference 
* Input: B_alive indicates whether Bob alive or dead  
*     C_alive indicates whether Charlie is alive or dead  
* Return: Change B_alive into false if Bob is killed.   
*       
*/ 
//Change C_alive into false if Charlie is killed. 
void strategy1(){
    cout.setf(std::ios::fixed);
	cout.setf(std::ios::showpoint);
	cout.precision(2);
    int AronWins=0;
    int BobWins=0;
    int CharlieWins=0;
    bool Aron=true;
    bool Charlie=true;
    bool Bob=true;
    cout<<"Testing strategy One 10000 times:"<<endl;
    for(int i =0; i<10000; i++){
        Aron=true;
        Charlie=true;
        Bob=true;
        while(at_least_two_alive(Aron,Bob,Charlie)){
            if(Aron){
                Aaron_shoots1(Bob, Charlie);
            }
            if(Bob){
                Bob_shoots(Aron, Charlie);
            }
            if(Charlie){
                Charlie_shoots(Aron, Bob);
            }
        }
        if(Aron){
                AronWins++;
        }
        if(Bob){
            BobWins++;
        }
        if(Charlie){
            CharlieWins++;

        }
    }
    cout<<"\tAron won "<<AronWins<<"/10000 duels or "<<AronWins/100.0<<"%"<<endl;
    cout<<"\tBob won "<<BobWins<<"/10000 duels or "<<BobWins/100.0<<"%"<<endl;
    cout<<"\tCharlie won "<<CharlieWins<<"/10000 duels or "<<CharlieWins/100.0<<"%"<<endl;
}
void strategy2(){
    cout.setf(std::ios::fixed);
	cout.setf(std::ios::showpoint);
	cout.precision(2);
    int AronWins=0;
    int BobWins=0;
    int CharlieWins=0;
    bool Aron=true;
    bool Charlie=true;
    bool Bob=true;
    cout<<"Testing strategy Two 10000 times:"<<endl;
    for(int i =0; i<10000; i++){
        Aron=true;
        Charlie=true;
        Bob=true;
        while(at_least_two_alive(Aron,Bob,Charlie)){
            if(Aron){
                Aaron_shoots2(Bob, Charlie);
            }
            if(Bob){
                Bob_shoots(Aron, Charlie);
            }
            if(Charlie){
                Charlie_shoots(Aron, Bob);
            }
        }
        if(Aron){
                AronWins++;
        }
        if(Bob){
            BobWins++;
        }
        if(Charlie){
            CharlieWins++;

        }
    }
    cout<<"\tAron won "<<AronWins<<"/10000 duels or "<<AronWins/100.0<<"%"<<endl;
    cout<<"\tBob won "<<BobWins<<"/10000 duels or "<<BobWins/100.0<<"%"<<endl;
    cout<<"\tCharlie won "<<CharlieWins<<"/10000 duels or "<<CharlieWins/100.0<<"%"<<endl;
}

void test_at_least_two_alive(void) { 
    cout << "Unit Testing 1: Function - at_least_two_alive()\n"; 
    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n"; 
    assert(true == at_least_two_alive(true, true, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n"; 
    assert(true == at_least_two_alive(false, true, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n"; 
    assert(true == at_least_two_alive(true,false,true));
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n"; 
    assert(true == at_least_two_alive(true,true,false));
        cout << "\tCase passed ...\n"; 
     cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n"; 
    assert(false == at_least_two_alive(false, false, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n"; 
    assert(false == at_least_two_alive(false, true, false)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n"; 
    assert(false == at_least_two_alive(true, false, false)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n"; 
    assert(false == at_least_two_alive(false, false, false)); 
        cout << "\tCase passed ...\n"; 
}

void test_Aaron_shoots1(void){
    cout << "Unit Testing 2: Function - Aaron_shoots1()\n"; 
    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n"; 
    assert(true == at_least_two_alive(true, true, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n"; 
    assert(true == at_least_two_alive(false, true, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n"; 
    assert(true == at_least_two_alive(true,false,true));
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n"; 
    assert(true == at_least_two_alive(true,true,false));
        cout << "\tCase passed ...\n"; 
     cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n"; 
    assert(false == at_least_two_alive(false, false, true)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n"; 
    assert(false == at_least_two_alive(false, true, false)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n"; 
    assert(false == at_least_two_alive(true, false, false)); 
        cout << "\tCase passed ...\n"; 
    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n"; 
    assert(false == at_least_two_alive(false, false, false)); 
        cout << "\tCase passed ...\n"; 
}

int main(){
    test_at_least_two_alive();

    strategy1();
    strategy2();
}

