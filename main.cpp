#include "mbed.h"
#include "GP2Y0E03.h"

DigitalOut  led( LED1 );
DigitalOut  vitalsign( LED4 );
AnalogIn    key0( p19 );
AnalogOut   ao( p18 );

I2C i2c( p28, p27 );
GP2Y0E03 distanceSensor(&i2c, 0x80);

#define PI          3.14159265
#define N_SAMPLES   15000
#define K           3.0
#define K2          10.0

Ticker          out;
short           sample[ N_SAMPLES ];
float           amp;
int             count    = 0;
float           ci  = 1.0;
float           base_tone;

#define     SHORT_HIGH  0
#define     SHORT_LOW   1
#define     CONTROL_DIRECTION   SHORT_LOW

enum Tone_list {
    Tone_A      = 0,
    Tone_Ais,
    Tone_H,
    Tone_C,
    Tone_Cis,
    Tone_D,
    Tone_Dis,
    Tone_E,
    Tone_Eis,
    Tone_F,
    Tone_G,
    Tone_Gis,
};

void init( void );
void out_sample();

int main()
{
    float   ai;
    int     count   = 0;
    
    init();

    while(1) {
        amp = key0 * 2.0;
        ai  = distanceSensor.rd();

#if (CONTROL_DIRECTION == SHORT_HIGH)
        ci  = (2.25 - ai * 1.5);
#else
        ci  = (0.75 + ai * 1.5);
#endif

        if ( (0.95 < ci) && (ci < 1.05) )
            led = 1;
        else
            led = 0;

        wait( 0.001 );
        
        vitalsign   = (count++ >> 8) & 0x1;
    }
}

void init( void )
{
#if 1
    for ( int i = 0; i < N_SAMPLES; i++ ) {
        sample[ i ] = (short)(32767.0 * sin( 2 * PI * ((float)i / (float)N_SAMPLES) ));
    }
#else
    for ( int i = 0; i < N_SAMPLES; i++ ) {
        sample[ i ] = (float)i / (float)N_SAMPLES;
    }
#endif

    base_tone   = (442.0 * pow( 2.0, (float)Tone_C / 12.0 )) /K2 * K;

    i2c.frequency( 400 * 1000 );
    out.attach( &out_sample, 1.0 / ((float)(N_SAMPLES / K) * K2) );
}

void out_sample()
{
    if ( amp < 0.05 )
        return;
        
    ao      = 0.5 + (amp * ((float)sample[ count % N_SAMPLES  ] / 65536.0));
    count  += (int)(base_tone * ci);
}
