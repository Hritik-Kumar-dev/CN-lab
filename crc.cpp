#include <iostream>
#include <cstring>

using namespace std;

// Function to perform CRC calculation
// ip: input bit string, op: output/working buffer, poly: generator polynomial, mode: 1 for sender, 0 for receiver
int crc(char *ip, char *op, char *poly, int mode) {
    strcpy(op, ip);
    
    // If sender mode, append zeros (length of polynomial - 1)
    if (mode) {
        for (size_t i = 1; i < strlen(poly); i++) {
            strcat(op, "0");
        }
    }

    // Binary division (XOR logic)
    for (size_t i = 0; i < strlen(ip); i++) {
        if (op[i] == '1') {
            for (size_t j = 0; j < strlen(poly); j++) {
                if (op[i + j] == poly[j])
                    op[i + j] = '0';
                else
                    op[i + j] = '1';
            }
        }
    }

    // Check if the remainder is all zeros
    for (size_t i = 0; i < strlen(op); i++) {
        if (op[i] == '1') return 0; // Error found or non-zero remainder
    }
    return 1; // No error
}

int main() {
    char ip[100], op[100], recv[100];
    // Generator polynomial: x^16 + x^12 + x^5 + 1
    char poly[] = "10001000000100001";

    // Matching the exact output format from your practical manual
    cout << "\n IMPLEMENT CYCLIC REDUNDANCY CHECK ERROR DETECTION ALGORITHM";
    cout << "\n ***********************************************************";

    cout << "\n\nEnter the input message in binary" << endl;
    cin >> ip;

    // Calculate CRC for transmission
    crc(ip, op, poly, 1);

    // Output transmitted message: original input + calculated remainder
    // op + strlen(ip) points to the start of the remainder in the buffer
    cout << "\nThe transmitted message is: " << ip << (op + strlen(ip)) << endl;

    cout << "\n\nEnter the recevied message in binary" << endl;
    cin >> recv;

    // Check received message against polynomial
    if (crc(recv, op, poly, 0)) {
        cout << "\nNo error in data" << endl;
    } else {
        cout << "\nError in data transmission has occurred" << endl;
    }

    return 0;
}