#include "mbed.h"
#include "MjGP2Y0E03.h"

DigitalOut  led( LED1 );
DigitalOut  vitalsign( LED4 );
AnalogIn    key0( p19 );
AnalogOut   ao( p18 );

I2C         i2c( p28, p27 );
MjGP2Y0E03  distanceSensor(&i2c, 0x80);

#define PI          3.14159265
#define K           3.0
#define K2          12.0

#define SQUELCH     0.0

#define N_SAMPLES   16384
short           *sample     = (short *)0x2007c000;

Ticker          in;
Ticker          out;
int             in_flag     = 0;
int             out_flag    = 0;
float           amp;
unsigned int    count    = 0;
float           ci  = 1.0;
float           ref_tone;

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

#define     REFERENCE_TONE  ((float)Tone_C)
#define     REFERENCE_PITCH 442.0

void init( void );
void set_in_flag();
void set_out_flag();

int main()
{
    float   ai;
    int     vc  = 0;

    init();

    while(1) {
        if ( in_flag ) {
            in_flag = 0;

            amp = (key0 < SQUELCH) ? 0.0 : key0 * 2.0;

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

            vitalsign   = (vc++ >> 4) & 0x1;
        }
    }
}



float waveform_generator( int i )
{
//#define WAVEFORM_SIN
//#define WAVEFORM_SAWTOOTH
#define WAVEFORM_CUSTOM_HARMONICS

    float   r;

#ifdef  WAVEFORM_SAWTOOTH
    r   = (float)i / (float)N_SAMPLES;
#endif

#ifdef  WAVEFORM_SIN
    r   = sin( 2.0 * PI * ((float)i / (float)N_SAMPLES) );
#endif

#ifdef  WAVEFORM_CUSTOM_HARMONICS

    typedef struct  element_st {
        float   frequency;
        float   amplitude;
        float   phase;
    }
    element;

#define REF_AMPLITUDE   1.0  
    element e[] = {
        { 1.0,      REF_AMPLITUDE / 1.0,    0 * PI },
//        { 2.0,      REF_AMPLITUDE / 2.0,    0 * PI },
        { 3.0,      REF_AMPLITUDE / 3.0,    0 * PI },
//        { 4.0,      REF_AMPLITUDE / 4.0,    0 * PI },
        { 5.0,      REF_AMPLITUDE / 5.0,    0 * PI },
//        { 6.0,      REF_AMPLITUDE / 4.0,    0 * PI },
        { 7.0,      REF_AMPLITUDE / 7.0,    0 * PI },
//        { 3.33333,  REF_AMPLITUDE / 2.0,    0 * PI },//  nonintegral harmonics 
//        { 11.9311,  REF_AMPLITUDE / 2.0,    0 * PI },//  nonintegral harmonics 
    };

    float   f;
    r   = 0.0;

    for ( int x = 0; x < sizeof( e ) / sizeof( element ); x++ ) {
        f   = e[ x ].frequency * 2.0 * PI * ((float)i / (float)N_SAMPLES);
        r  += e[ x ].amplitude * cos( e[ x ].phase ) * sin( f );
        r  += e[ x ].amplitude * sin( e[ x ].phase ) * cos( f );
    }
#endif
    return ( r );
}

void init( void )
{
    for ( int i = 0; i < N_SAMPLES; i++ ) {
        sample[ i ] = (short)(32767.0 * waveform_generator( i ));
    }

    ref_tone   = (REFERENCE_PITCH * pow( 2.0, REFERENCE_TONE / 12.0 )) /K2 * K;

    i2c.frequency( 400 * 1000 );

    printf( "output sampling freq = %f kHz\r\n", ((float)(N_SAMPLES / K) * K2) / 1000.0 );

    in.attach( &set_in_flag, 1.0 / 100.0 );
    out.attach( &set_out_flag, 1.0 / ((float)(N_SAMPLES / K) * K2) );
}

void set_in_flag()
{
    in_flag    = 1;
}

void set_out_flag()
{
    ao      = 0.5 + (amp * ((float)sample[ count & 0x3FFF ] / 65536.0));
    count  += (int)(ref_tone * ci);
    out_flag    = 1;
}
