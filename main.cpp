#include "mbed.h"
#include "GP2Y0E03.h"

DigitalOut myled(LED1);
//AnalogIn    ai( p20 );
AnalogIn    key0( p19 );
AnalogOut   ao( p18 );

I2C i2c( p28, p27 );
GP2Y0E03 distanceSensor(&i2c, 0x80);

#define PI          3.14159265
#define N_SAMPLES   7000

Ticker  out;
float   sample[ N_SAMPLES ];
float   amp;
int     count    = 0;
float   ci  = 1.0;

void init( void )
{
#if 1
    for ( int i = 0; i < N_SAMPLES; i++ )
    {
        sample[ i ] = sin( 2 * PI * ((float)i / (float)N_SAMPLES) ) * 0.5 + 0.5;
    }
#else
    for ( int i = 0; i < N_SAMPLES; i++ )
    {
        sample[ i ] = (float)i / (float)N_SAMPLES;
    }
#endif
}

void out_sample()
{
    ao      = amp * sample[ count % N_SAMPLES  ];
    count  += ci;
}


int main() {
    init();
    i2c.frequency(400000);
    out.attach( &out_sample, 1.0 / ((float)(N_SAMPLES / 3.5) * 10.0) );
    float   ai;
    while(1) {
        ai  = distanceSensor.rd();

        
//        ci  = (int)((2.0 * 52.3251) * (ai + 1.0));
        ci  = (int)(52.3251 * 3.5 *  (2.25 - ai * 1.5));
        amp = key0;
//        ci  = (int)(44.0 * (ai + 1.0));
        wait( 0.001 );
    }
}
