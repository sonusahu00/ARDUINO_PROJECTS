
//RF Transmitter and Receiver

//Below is the Transmitter Program

// Include RadioHead Amplitude Shift Keying Library
#include <RH_ASK.h>
// Include dependant SPI Library 
#include <SPI.h> 

// Create Amplitude Shift Keying Object
RH_ASK rf_driver;
//Serial.println("setup");

void setup()
{
    Serial.begin(9600);
    Serial.println("setup");
    // Initialize ASK Object
    rf_driver.init();
    
}

void loop()
{
    const char *msg = "Welcome to ATL LAB";
    rf_driver.send((uint8_t *)msg, strlen(msg));

    Serial.println("loop");

    if(rf_driver.send((uint8_t *)msg, strlen(msg))){
        Serial.println("okk");
    }
    else {
        Serial.println("notokk");
    }
    
    rf_driver.waitPacketSent();
    if(rf_driver.send((uint8_t *)msg, strlen(msg))){
        Serial.println("ok");
    }
    else {
        Serial.println("notok");
    }
    delay(1000);
}
