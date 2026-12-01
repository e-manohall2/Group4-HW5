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
    bool bob = true;
    bool charlie = true;
    cout << "Unit Testing 2: Function - Aaron_shoots1(Bob_alive, Charlie_alive)\n"; 

    cout << "\tCase 1: Bob alive, Charlie alive\n"; 
    cout<<"\t\tAaron is shooting at Charlie"<<endl;
    Aaron_shoots1(bob,charlie);
    cout<<"\t\t"<<(charlie==true?"Aaron Missed":"Charlie is dead")<<endl;
    assert(bob == true); 

    bob =false;
    charlie=true;
    cout << "\tCase 2: Bob dead, Charlie alive\n"; 
    cout<<"\t\tAaron is shooting at Charlie"<<endl;
    Aaron_shoots1(bob,charlie);
    cout<<"\t\t"<<(charlie==true?"Aaron Missed":"Charlie is dead")<<endl;
    assert(bob == false); 

    bob =true;
    charlie=false;
    cout << "\tCase 3: Bob alive, Charlie dead\n"; 
    cout<<"\t\tAaron is shooting at Bob"<<endl;
    Aaron_shoots1(bob,charlie);
    cout<<"\t\t"<<(bob==true?"Aaron Missed":"Bob is dead")<<endl;
    assert(charlie == false); 

}
void test_Bob_shoots(void){
    bool Aaron = true;
    bool charlie = true;
    cout << "Unit Testing 3: Function - Bob_shoots(Aaron_alive, Charlie_alive)\n"; 

    cout << "\tCase 1: Aaron alive, Charlie alive\n"; 
    cout<<"\t\tBob is shooting at Charlie"<<endl;
    Bob_shoots(Aaron,charlie);
    cout<<"\t\t"<<(charlie==true?"Bob Missed":"Charlie is dead")<<endl;
    assert(Aaron == true); 

    Aaron =false;
    charlie=true;
    cout << "\tCase 2: Aaron dead, Charlie alive\n"; 
    cout<<"\t\tBob is shooting at Charlie"<<endl;
    Bob_shoots(Aaron,charlie);
    cout<<"\t\t"<<(charlie==true?"Bob Missed":"Charlie is dead")<<endl;
    assert(Aaron == false); 

    Aaron =true;
    charlie=false;
    cout << "\tCase 3: Aaron alive, Charlie dead\n"; 
    cout<<"\t\tBob is shooting at Aaron"<<endl;
    Bob_shoots(Aaron,charlie);
    cout<<"\t\t"<<(Aaron==true?"Bob Missed":"Aaron is dead")<<endl;
    assert(charlie == false);

}
void test_Charlie_shoots(void){
    bool Aaron = true;
    bool bob = true;
    cout << "Unit Testing 4: Function - Charlie_shoots(Aaron_alive, Bob_alive)\n"; 

    cout << "\tCase 1: Aaron alive, Bob alive\n"; 
    cout<<"\t\tCharlie is shooting at Bob"<<endl;
    Charlie_shoots(Aaron,bob);
    cout<<"\t\t"<<"Bob is dead"<<endl;
    assert(Aaron == true && bob==false); 

    Aaron =true;
    bob=false;
    cout << "\tCase 2: Aaron alive, Bob dead\n"; 
    cout<<"\t\tCharlie is shooting at Aaron"<<endl;
    Charlie_shoots(Aaron,bob);
    cout<<"\t\t"<<"Aaron is dead"<<endl;
    assert(Aaron == false && bob ==false); 

    Aaron =false;
    bob=true;
    cout << "\tCase 3: Aaron dead, Bob alive\n"; 
    cout<<"\t\tCharlie is shooting at Bob"<<endl;
    Charlie_shoots(Aaron,bob);
    cout<<"\t\t"<<"Bob is dead"<<endl;
    assert(Aaron == false && bob==false); 
}

void test_Aaron_shoots2(void){
    bool bob = true;
    bool charlie = true;
    cout << "Unit Testing 5: Function - Aaron_shoots2(Bob_alive, Charlie_alive)\n"; 

    cout << "\tCase 1: Bob alive, Charlie alive\n"; 
    cout<<"\t\tAaron intentionally misses his first shot"<<endl;
    Aaron_shoots2(bob,charlie);
    cout<<"\t\t"<<"Aaron Missed"<<endl;
    assert(bob == true && charlie==true); 

    bob =false;
    charlie=true;
    cout << "\tCase 2: Bob dead, Charlie alive\n"; 
    cout<<"\t\tAaron is shooting at Charlie"<<endl;
    Aaron_shoots2(bob,charlie);
    cout<<"\t\t"<<(charlie==true?"Aaron Missed":"Charlie is dead")<<endl;
    assert(bob == false); 
    
    bob =true;
    charlie=false;
    cout << "\tCase 3: Bob alive, Charlie dead\n"; 
    cout<<"\t\tAaron is shooting at Bob"<<endl;
    Aaron_shoots2(bob,charlie);
    cout<<"\t\t"<<(bob==true?"Aaron Missed":"Bob is dead")<<endl;
    assert(charlie == false); 




}
int main(){
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();
    cout<<endl;
    strategy1();
    strategy2();
}

