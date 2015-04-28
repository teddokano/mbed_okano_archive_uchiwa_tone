#include "mbed.h"
#include "GP2Y0E03.h"

DigitalOut  led( LED1 );
AnalogIn    key0( p19 );
AnalogOut   ao( p18 );

I2C i2c( p28, p27 );
GP2Y0E03 distanceSensor(&i2c, 0x80);

#define PI          3.14159265
#define N_SAMPLES   15000
#define K           3.0

Ticker          out;
short           sample[ N_SAMPLES ];
float           amp;
int             count    = 0;
float           ci  = 1.0;

void init( void )
{
#if 1
    for ( int i = 0; i < N_SAMPLES; i++ )
    {
        sample[ i ] = (short)(32767.0 * sin( 2 * PI * ((float)i / (float)N_SAMPLES) ));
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
    ao      = 0.5 + (amp * ((float)sample[ count % N_SAMPLES  ] / 65536.0));
    count  += (int)(52.3251 * K * ci);
}


int main() {
    init();
    i2c.frequency(400000);
    out.attach( &out_sample, 1.0 / ((float)(N_SAMPLES / K) * 10.0) );
    float   ai;
    while(1) {
        ai  = distanceSensor.rd();

        
        ci  = (2.25 - ai * 1.5);
        amp = key0 * 2.0;
        
        if ( (0.95 < ci) && (ci < 1.05) )
            led = 1;
        else
            led = 0;
            
        wait( 0.001 );
    }
}
