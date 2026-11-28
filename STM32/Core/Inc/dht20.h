#ifndef INC_DHT20_H_
#define INC_DHT20_H_

void dht20_init(void);
void dht20_trigger(void);           // Start a measurement
void dht20_read(void);              // Read the result >= 80 ms later; updates temperature, humidity

#endif /* INC_DHT20_H_ */
