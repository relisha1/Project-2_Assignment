#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Device{

    char name[30];
    int type;

    union{
        float temperature;
        int pressure;
        float voltage;
    } reading;
};

void temperature_monitor(struct Device *d);
void pressure_monitor(struct Device *d);
void battery_monitor(struct Device *d);

void process_device(struct Device *d, void (*callback)(struct Device*))
{
    callback(d);
}

int main()
{
    srand(time(NULL));

    int n=10;

    struct Device *devices;
    devices = malloc(n*sizeof(struct Device));

    for(int i=0;i<n;i++)
    {
        int type = rand()%3;
        devices[i].type = type;

        if(type==0)
        {
            strcpy(devices[i].name,"TempSensor");
            devices[i].reading.temperature = rand()%100;
        }
        else if(type==1)
        {
            strcpy(devices[i].name,"PressureSensor");
            devices[i].reading.pressure = rand()%200;
        }
        else
        {
            strcpy(devices[i].name,"BatterySensor");
            devices[i].reading.voltage = (rand()%50)/10.0;
        }
    }

    printf("Device Monitoring Simulation\n\n");

    for(int i=0;i<n;i++)
    {
        if(devices[i].type==0)
            process_device(&devices[i],temperature_monitor);

        else if(devices[i].type==1)
            process_device(&devices[i],pressure_monitor);

        else
            process_device(&devices[i],battery_monitor);
    }

    free(devices);

    return 0;
}

void temperature_monitor(struct Device *d)
{
    printf("%s -> Temperature: %.2f C\n",d->name,d->reading.temperature);
}

void pressure_monitor(struct Device *d)
{
    printf("%s -> Pressure: %d Pa\n",d->name,d->reading.pressure);
}

void battery_monitor(struct Device *d)
{
    printf("%s -> Voltage: %.2f V\n",d->name,d->reading.voltage);
}
