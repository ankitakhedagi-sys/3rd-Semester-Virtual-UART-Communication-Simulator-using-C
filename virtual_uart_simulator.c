#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 64
#define DATA_BITS 8

typedef struct {
    char data[BUFFER_SIZE];
    int head;
    int tail;
} UARTBuffer;

typedef struct {
    int dataBits;
    char parity;
    int stopBits;
} UARTConfig;

void initBuffer(UARTBuffer *buffer) {
    buffer->head = 0;
    buffer->tail = 0;
}

int bufferEmpty(const UARTBuffer *buffer) {
    return buffer->head == buffer->tail;
}

void enqueue(UARTBuffer *buffer, char value) {
    if (buffer->head < BUFFER_SIZE) {
        buffer->data[buffer->head++] = value;
    }
}

char dequeue(UARTBuffer *buffer) {
    if (!bufferEmpty(buffer)) {
        return buffer->data[buffer->tail++];
    }

    return '\0';
}

int calculateEvenParity(unsigned char value) {
    int parity = 0;

    while (value) {
        parity ^= (value & 1U);
        value >>= 1;
    }

    return parity;
}

void transmitFrame(unsigned char value, const UARTConfig *config) {
    printf("TX Frame: ");

    // Start bit
    printf("0 ");

    // Data bits, least significant bit first
    for (int i = 0; i < config->dataBits; i++) {
        printf("%d ", (value >> i) & 1U);
    }

    // Optional parity bit
    if (config->parity == 'E') {
        printf("%d ", calculateEvenParity(value));
    }

    // Stop bit(s)
    for (int i = 0; i < config->stopBits; i++) {
        printf("1 ");
    }

    printf("\\n");
}

int main(void) {
    UARTBuffer txBuffer;
    UARTBuffer rxBuffer;

    UARTConfig config = {
        .dataBits = 8,
        .parity = 'N',
        .stopBits = 1
    };

    char message[BUFFER_SIZE];

    initBuffer(&txBuffer);
    initBuffer(&rxBuffer);

    printf("=== VIRTUAL UART COMMUNICATION SIMULATOR ===\\n");
    printf("Configuration: %d data bits, %c parity, %d stop bit\\n",
           config.dataBits, config.parity, config.stopBits);

    printf("Enter a message to transmit: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\\n")] = '\0';

    for (size_t i = 0; i < strlen(message); i++) {
        enqueue(&txBuffer, message[i]);
    }

    printf("\\n--- Transmission ---\\n");

    while (!bufferEmpty(&txBuffer)) {
        unsigned char value = (unsigned char)dequeue(&txBuffer);

        transmitFrame(value, &config);

        // Simulate successful reception
        enqueue(&rxBuffer, (char)value);
    }

    printf("\\n--- Reception ---\\n");
    printf("RX Data: ");

    while (!bufferEmpty(&rxBuffer)) {
        printf("%c", dequeue(&rxBuffer));
    }

    printf("\\n\\nTransmission completed successfully.\\n");

    return 0;
}
