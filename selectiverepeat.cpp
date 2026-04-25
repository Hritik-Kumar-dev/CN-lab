#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function Prototypes
int receiver(int temp1);
int nack(int temp1);
int simulate(int winsize);

int main() {
    int temp1, temp2, temp3, temp4, temp5, i;
    int winsize = 8, noframes, moreframes;
    
    // Seed the random number generator for different results each run
    srand(time(0));

    // Initialize tracking variables
    temp4 = 0; // Current frame being sent
    temp1 = 0; // Frames to send in current batch
    temp2 = 0; // Receiver status
    temp3 = 0; // Total frames successfully received
    temp5 = 0; // Frame number for NACK

    // Generate a random number of frames for the simulation (e.g., between 5 and 15)
    noframes = (rand() % 11) + 5; 
    cout << "\n Number of frames is " << noframes << endl;

    moreframes = noframes;

    while (moreframes >= 0) {
        temp1 = simulate(winsize);
        winsize = temp1;
        
        int start_frame = noframes - moreframes;
        int end_frame = start_frame + temp1;
        
        if (end_frame > noframes) end_frame = noframes;

        // Send a batch of frames
        for (i = start_frame; i <= end_frame; i++) {
            cout << "\n Sending frame " << i;
        }

        temp2 = receiver(temp1);
        temp3 += temp2;
        
        // Simulate a Negative Acknowledgement (NACK)
        temp5 = nack(temp1);

        if (temp5 != 0) {
            cout << "\n No acknowledgement for the frames " << temp5;
            cout << "\n Retransmitting frame " << temp5;
        }

        moreframes -= temp1;
        
        // Reset window size if it reaches 0
        if (winsize <= 0) winsize = 8;
        
        if (moreframes < 0) break;
    }

    cout << "\n\n End of sliding window protocol selective reject " << endl;

    return 0;
}

// Function to simulate receiver activity
int receiver(int temp1) {
    if (temp1 <= 0) return 0;
    return rand() % temp1;
}

// Function to simulate a NACK (missing acknowledgement)
int nack(int temp1) {
    if (temp1 <= 0) return 0;
    return rand() % temp1;
}

// Function to simulate the number of frames to send based on window size
int simulate(int winsize) {
    int temp = (rand() % winsize) + 1;
    return temp;
}