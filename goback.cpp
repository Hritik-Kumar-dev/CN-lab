#include <iostream>
#include <cstdio>

using namespace std;

int main() {
    char sender[50], receiver[50];
    int i, winsize;

    // Formatting matches the practical manual exactly
    cout << "\n IMPLEMENT GO BACK N SLIDING WINDOW PROTOCOL";
    cout << "\n *******************************************";

    cout << "\n\n Enter the windows size : ";
    cin >> winsize;

    cout << "\n Sender window is expanded to store message or window \n";
    cout << "\n Enter the data to be sent: ";
    
    // Using cin to read the data string
    cin >> sender;

    // Simulate sending the data by copying to receiver buffer
    for (i = 0; i < winsize; i++) {
        receiver[i] = sender[i];
    }
    receiver[i] = '\0'; // Properly null-terminate the string

    cout << "\n Message send by the sender: " << sender;
    
    cout << "\n\n Window size of receiver is expanded\n";
    cout << "\n Acknowledgement from receiver \n";

    // Simulate sending acknowledgements for each frame in the window
    for (i = 0; i < winsize; i++) {
        cout << "\n Ack: " << i;
    }

    cout << "\n\n Message received by receiver is : " << receiver;
    cout << "\n Window size of receiver is shrinked \n";

    return 0;
}