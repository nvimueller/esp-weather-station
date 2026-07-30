#define serial_begin(baud)              Serial.begin(baud)
#define serial_println(msg)             Serial.println(msg)
#define serial_print(msg)               Serial.print(msg)
#define sensor_begin()                  sensor.begin()
#define start_temperature()             sensor.startTemperature()
#define get_temperature(temperature)    sensor.getTemperature(temperature)

#include <SFE_BMP180.h>
#include <Wire.h>

#define altitude 28

SFE_BMP180 sensor;

char status;
double temperature;
double pressure;
double relative_pressure;

void setup() {
    serial_begin(9600);
    if (sensor_begin()) {
        serial_println("initialisation successful");
    } else {
        serial_println("initialisation failed");
        while (1);
    }
}

void loop() {
    status = start_temperature();
    if (status != 0) {
        delay(status);
        status = get_temperature(temperature);
        if (status != 0) {
            serial_print("temperature: ");
            serial_print(temperature);
            serial_println(" °C");
        }
    } else {
        serial_println("error in reading sensor");
    }

    serial_println("=============");
    delay(5000);
}