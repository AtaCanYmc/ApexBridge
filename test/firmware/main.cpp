#if defined(ESP8266)
// The ESP8266 Arduino core declares these entry points with C linkage.
extern "C" void setup() {}
extern "C" void loop() {}
#else
void setup() {}
void loop() {}
#endif
