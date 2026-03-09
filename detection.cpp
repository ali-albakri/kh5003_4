#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    bool isdeadlock = false; //variable to track if deadlock is present
    int proc; //num of processes
    int res; //num of resource types

    ifstream input("input.txt");
    ofstream output("output.txt");
    input >> proc;
    input >> res;
 
    vector<int> E(res); 
    vector<int> A(res);
    vector<vector<int>> C(proc, vector<int>(res));
    vector<vector<int>> R(proc, vector<int>(res));

    for(int i = 0; i < res; i++){ //reads existing resource vector E
        input >> E[i];
    }
    for(int i = 0; i < proc; i++){ //reads current allocation matrix C
        for(int j = 0; j < res; j++){
            input >> C[i][j];
        }
    }
    for(int i = 0; i < proc; i++){ //reading request metrix R
        for(int j = 0; j < res; j++){
            input >> R[i][j];
        }
    } 

    //calculate available resources to available resource vector A
    for(int j = 0; j < res; j++) { //loop through resource type
        int sum = 0; //stores allocated unit of resource j
        for(int i = 0; i < proc; i++){
            sum += C[i][j]; //sum of resource j being used by each process
        }
        A[j] = E[j] - sum; //total existing resource - total allocated resource
    }

    vector<bool> F(proc, false); //finish vector tracks bool of which process can be completed
    //also they are all marked as false initially as they are not done
    bool progessflag = true; //this is used to verify if one process can complete

    while(progessflag) {
        progessflag = false; //reset progress at start of each iteration
        for(int i = 0; i < proc; i++) { //checks each process
            if(F[i]) { //if process finished skip it
                continue;
            }
            bool canrun = true; //bool for assuming process can run
            for(int j = 0; j < res; j++) { //check all the resource requests
                if(R[i][j] > A[j]) { //if process needs more than available
                    canrun = false; //cannot run
                    break; //and stops checking for this process
                }
            }

            if(canrun) { //if process can run with the available resources
                for(int j = 0; j < res; j++)
                    A[j] += C[i][j]; //when process is done, we add the resources back to available vector A
                F[i] = true; //mark the process as finish
                progessflag = true;
            }
        }
    }

    output << "| Deadlock Detection |" << endl;
    output << endl << "Processes: " << proc << endl;
    output << "Resource Types: " << res << endl;
    
    output << endl << "Available Resources:" << endl;
    for(int i = 0; i < res; i++)
        output << "R" << i << ": " << A[i] << endl; //print available count for each resource

    for(int i = 0; i < proc; i++) { //loops for all processes
        if(!F[i]) { // if a process does not finish
            isdeadlock = true; //deadlock bool turns true
        }
    }

    if(!isdeadlock) {
        output << endl << "- No Deadlock Detected -" << endl;
    }
    else {

        output << endl << "- Deadlock Detected -" << endl;
        output << endl << "Processes that encountered deadlock:" << endl;
        for(int i = 0; i < proc; i++) {
            if(!F[i]) // if process never finished
                output << "P" << i << endl; //output the process index
        }
    }
    input.close();
    output.close();
    return 0;
}