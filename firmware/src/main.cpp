#include <DeviceMenager.h>

void setup()
{
	DeviceMenager::Instance().Run();
}

void loop()
{
}

extern "C" void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
	Serial.println("!!! STACK OVERFLOW detected !!!");
	Serial.print("Task: ");
	Serial.println(pcTaskName ? pcTaskName : "unknown");
	// zatrzymaj się tu w debug, żeby móc odczytać log
	esp_restart(); // albo while(1);
}

extern "C" void vApplicationMallocFailedHook(void)
{
	Serial.println("!!! MALLOC FAILED !!!");
	esp_restart(); // lub while(1)
}