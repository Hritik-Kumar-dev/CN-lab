#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

#define MAX_SEQ 1
#define TOT_PACK 5

typedef struct {
    int data;
} packet;

typedef struct {
    int kind;
    int seq;
    int ack;
    packet info;
} frame;

typedef enum { frame_arrival, error, time_out } event_type;

// Global variables to simulate physical medium
frame data1;
char turn = 's';
int disc = 0;
int packet_count = 1;

// Function Prototypes
void sender();
void receiver();
void from_network_layer(packet *buffer);
void to_physical_layer(frame *s);
void to_network_layer(packet *buffer);
void from_physical_layer(frame *buffer);
void wait_for_event_sender(event_type *e);
void wait_for_event_receiver(event_type *e);

#define inc(k) if(k < MAX_SEQ) k++; else k = 0;

int main() {
    cout << "\n STOP AND WAIT PROTOCOL FOR NOISY CHANNEL";
    cout << "\n****************************************";

    while (!disc) {
        sender();
        receiver();
    }

    return 0;
}

void sender() {
    static int frame_to_send = 0;
    static frame s;
    packet buffer;
    event_type event;
    static int flag = 0;

    // Initial frame transmission
    if (flag == 0) {
        from_network_layer(&buffer);
        s.info = buffer;
        s.seq = frame_to_send;
        cout << "\nSender information \t" << s.info.data;
        cout << "\nSequence no: \t" << s.seq << "\n";
        
        turn = 'r';
        to_physical_layer(&s);
        flag = 1;
    }

    wait_for_event_sender(&event);

    if (turn == 's' && !disc) {
        if (event == frame_arrival) {
            from_network_layer(&buffer);
            inc(frame_to_send);
            s.info = buffer;
            s.seq = frame_to_send;
            
            cout << "\nSender information \t" << s.info.data;
            cout << "\nSequence no: \t" << s.seq << "\n";
            
            turn = 'r';
            to_physical_layer(&s);
        }
    }
}

void receiver() {
    static int frame_expected = 0;
    frame s, r;
    event_type event;

    wait_for_event_receiver(&event);

    if (turn == 'r') {
        if (event == frame_arrival) {
            from_physical_layer(&r);
            if (r.seq == frame_expected) {
                to_network_layer(&r.info);
                inc(frame_expected);
            } else {
                cout << "\nReceiver: Acknowledgement resent\n";
            }
            turn = 's';
            to_physical_layer(&s);
        }
    }
}

void from_network_layer(packet *buffer) {
    buffer->data = packet_count;
    packet_count++;
}

void to_physical_layer(frame *s) {
    data1 = *s;
}

void from_physical_layer(frame *buffer) {
    *buffer = data1;
}

void wait_for_event_sender(event_type *e) {
    if (turn == 's') {
        *e = frame_arrival;
    }
}

void wait_for_event_receiver(event_type *e) {
    if (turn == 'r') {
        *e = frame_arrival;
    }
}

void to_network_layer(packet *buffer) {
    cout << "Receiver: packet received \t" << buffer->data;
    cout << "\nAcknowledgement sent \n";

    if (buffer->data >= TOT_PACK) {
        disc = 1;
        cout << "\nDiscontinue\n";
    }
}