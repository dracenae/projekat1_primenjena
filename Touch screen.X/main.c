#include<p30fxxxx.h>
#include <stdlib.h>
#include "driverGLCD.h"
#include "adc.h"
#include "Tajmeri.h"
#include "mq3_display_plot.h"

_FOSC(CSW_FSCM_OFF & XT_PLL4);//instruction takt je isti kao i kristal//
//_FOSC(CSW_ON_FSCM_OFF & HS3_PLL4);
_FWDT(WDT_OFF);
_FGS(CODE_PROT_OFF);

unsigned int X, Y,x_vrednost, y_vrednost;
int n=0;
unsigned int buf [20];
unsigned int zavrseno = 0;
unsigned char tempRX;

//const unsigned int ADC_THRESHOLD = 900; 
const unsigned int AD_Xmin =220;
const unsigned int AD_Xmax =3642;
const unsigned int AD_Ymin =520;
const unsigned int AD_Ymax =3450;


unsigned int broj,broj1,broj2,temp0,temp1,temp2;

volatile unsigned int t1_tick_flag = 0;
int plot_x;

//#define DRIVE_A PORTBbits.RB10
//#define DRIVE_B PORTCbits.RC13
#define DRIVE_A PORTCbits.RC13
#define DRIVE_B PORTCbits.RC14


// ------------------------------------------------------  
// GLCD Picture name: koordinatniSistem.bmp            
// GLCD Model: KS0108 128x64            
// ------------------------------------------------------  

const char KoordinatniSistem_bmp[1024]  = {
   0,  4,  6,255,  6,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,255,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,255,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,255,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,255,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,127, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 
  64, 64, 64, 64, 64, 64, 64, 64, 64,240,224, 64,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
 252,  4,  4,  4,  4,228, 20, 20, 20,228,  4,244,148,148,148,228, 
   4,244,148,148,148,  4, 20, 20,244, 20, 20,  4,  4,  4,  4,252, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
  31, 16, 16, 16, 16, 19, 20, 20, 20, 19, 16, 23, 16, 16, 16, 16, 
  16, 23, 20, 20, 20, 16, 16, 16, 23, 16, 16, 16, 16, 16, 16, 31, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 

};

void ConfigureTSPins(void)
{
	//ADPCFGbits.PCFG10=1;
	//ADPCFGbits.PCFG7=digital;

	//TRISBbits.TRISB10=0;
	TRISCbits.TRISC13=0;
    TRISCbits.TRISC14=0;
	
	//LATCbits.LATC14=0;
	//LATCbits.LATC13=0;
}

//SERIJSKSA KOMUNIKACIJA
void initUART1(void)
{
    U1BRG=0x0040;//ovim odredjujemo baudrate

    U1MODEbits.ALTIO=0;//biramo koje pinove koristimo za komunikaciju: osnovne (RF2 I RF3)

    IEC0bits.U1RXIE=1;//omogucavamo rx1 interupt

    U1STA&=0xfffc;

    U1MODEbits.UARTEN=1;//ukljucujemo ovaj modul

    U1STAbits.UTXEN=1;//ukljucujemo predaju
}


void __attribute__((__interrupt__)) _U1RXInterrupt(void) 
{
    if(IFS0bits.U1RXIF)
    {
        IFS0bits.U1RXIF = 0;
        tempRX=U1RXREG;
        if(tempRX == 10 || tempRX == 13)
        {
            if(n>0)
            {
                zavrseno = 1;
            }
        }
        else 
        {
            buf[n]=tempRX;
            if(n<19)
            {
                n++;
            } 
            else
            {
                n = 0;
            }
              
        }
       
    }

} 

void WriteUART1(unsigned int data)
{
	  while(!U1STAbits.TRMT);

    if(U1MODEbits.PDSEL == 3)
        U1TXREG = data;
    else
        U1TXREG = data & 0xFF;
}

/***********************************************************************
* Ime funkcije      : WriteUART1dec2string                     		   *
* Opis              : Funkcija salje 4-cifrene brojeve (cifru po cifru)*
* Parameteri        : unsigned int data-podatak koji zelimo poslati    *
* Povratna vrednost : Nema                                             *
************************************************************************/
void WriteUART1dec2string(unsigned int data)
{
	unsigned char temp;

	temp=data/1000;
	WriteUART1(temp+'0');
	data=data-temp*1000;
	temp=data/100;
	WriteUART1(temp+'0');
	data=data-temp*100;
	temp=data/10;
	WriteUART1(temp+'0');
	data=data-temp*10;
	WriteUART1(data+'0');
}
void RS232_putst(register const char*str)
{
    while((*str)!=0)
    {
        WriteUART1(*str);
        if(*str==13)WriteUART1(10);
        if(*str==10)WriteUART1(13);
        str++;
    }
}


void Delay(unsigned int N)
{
	unsigned int i;
	for(i=0;i<N;i++);
}

void Touch_Panel (void)
{
// vode horizontalni tranzistori
	DRIVE_A = 1;  
	DRIVE_B = 0;
    
     LATCbits.LATC13=1;
     LATCbits.LATC14=0;

	Delay(500); //cekamo jedno vreme da se odradi AD konverzija
				
	// ocitavamo x	
	x_vrednost = temp0;//temp0 je vrednost koji nam daje AD konvertor na BOTTOM pinu		

	// vode vertikalni tranzistori
     LATCbits.LATC13=0;
     LATCbits.LATC14=1;
	DRIVE_A = 0;  
	DRIVE_B = 1;

	Delay(500); //cekamo jedno vreme da se odradi AD konverzija
	
	// ocitavamo y	
	y_vrednost = temp1;// temp1 je vrednost koji nam daje AD konvertor na LEFT pinu	
	
//Ako �elimo da nam X i Y koordinate budu kao rezolucija ekrana 128x64 treba skalirati vrednosti x_vrednost i y_vrednost tako da budu u opsegu od 0-128 odnosno 0-64
//skaliranje x-koordinate

    X=(x_vrednost-161)*0.03629;



//X= ((x_vrednost-AD_Xmin)/(AD_Xmax-AD_Xmin))*128;	
//vrednosti AD_Xmin i AD_Xmax su minimalne i maksimalne vrednosti koje daje AD konvertor za touch panel.


//Skaliranje Y-koordinate
	Y= ((y_vrednost-500)*0.020725);

//	Y= ((y_vrednost-AD_Ymin)/(AD_Ymax-AD_Ymin))*64;
}


	
void __attribute__((__interrupt__)) _ADCInterrupt(void) 
{
		
    
     /*za displej*/
   	temp0=ADCBUF0;
	temp1=ADCBUF1;
    
        /*za mq3*/		
    temp2=ADCBUF2;

        


	

    IFS0bits.ADIF = 0;
} 

void Write_GLCD(unsigned int data)
{
unsigned char temp;

temp=data/1000;
Glcd_PutChar(temp+'0');
data=data-temp*1000;
temp=data/100;
Glcd_PutChar(temp+'0');
data=data-temp*100;
temp=data/10;
Glcd_PutChar(temp+'0');
data=data-temp*10;
Glcd_PutChar(data+'0');
}
/*tajmer se koristi za periodicno ocitavanje mq3 senzora*/


void __attribute__((__interrupt__, no_auto_psv)) _T1Interrupt(void)
{
    t1_tick_flag = 1;
    IFS0bits.T1IF = 0; // or _T1IF = 0;
}
void main(void)
{
    enum STATE{SETUP, START, SENZORMQ3, ISCRTAVANJE, FOTOOTPORNIK, PIRSENZOR, MOTORSERVO};
    enum STATE stanje = SETUP;
    
	ConfigureLCDPins();
	ConfigureTSPins();

	GLCD_LcdInit();

	GLCD_ClrScr();
    initUART1();
	
	ADCinit();
	ConfigureADCPins();
	ADCON1bits.ADON=1;


    Init_T1();


	while(1)
	{          

       Touch_Panel ();
       
     
    
        
        /*za Mq3 analogni ulaz*/
        		TRISBbits.TRISB11=1;
                ADCinit();//inicijalizacija AD konvertora
            	ADCON1bits.ADON=1;//pocetak Ad konverzije 

        switch (stanje){

               case SETUP:
                                /*crtanje koo sistema*/
                                    GoToXY(0,0);
                                    GLCD_DisplayPicture (KoordinatniSistem_bmp);
                                    plot_x=2;
                                    
                            stanje = START;
                                    
                        
                break;
            case START:
           

                                    if(zavrseno ==1)
                            {   RS232_putst("2");
                                if(buf[0]=='K' && buf[1]=='R' && buf[2]=='E' && buf[3]=='N' && buf[4]=='I' && n==5)
                                {

                                    RS232_putst("Pocetak rada\r\n");

                                    for(broj1=0;broj1<3000;broj1++)
                                    for(broj2=0;broj2<1000;broj2++);
                                }
                                zavrseno = 0;
                                buf[0] = 0; 
                                n = 0;
                            }
                
                
                 
             
                
                
                        stanje= SENZORMQ3;
                break;
            case SENZORMQ3:
             stanje= ISCRTAVANJE;
                    /*ovo stanje moze da se obrise, skalirano temp2 je ulazna prom za crtanje po ekranu*/
                    /*za sad je ovde sve ostalo*/

                    /*ide od 0 do 4095*/
                    /*treba skalirati na dimenzije ekrana */
                            WriteUART1(' ');
                    WriteUART1dec2string(temp2);
                   
                                                    // proveri dugme 
                                    if ((40<X)&&(X<80)&& (1<Y)&&(Y<15))
                                    {  
                                    
                                    stanje = SETUP;
                                    }     
                
                break;
            case ISCRTAVANJE:
/*chwck timer flag with if*/
                            
                            // if (x>= xmax){stop drawing, inc reaseng, x=0}
                            // else{x++; plot the mq3 value:Y je skalirano temp2
                            /* if ((1<X)&&(X<120)&& (17<Y)&&(Y<60))
                                 LcdSetDot(X,64-Y);
                                 else if... ako je y izvan granice, nacrtaj na granici*/
                        unsigned int raw_mq3;
                         unsigned int y_sensor;
                                    if (t1_tick_flag){
                                                          if(plot_x<120)  {
                                                                t1_tick_flag = 0;

                                                               raw_mq3 = temp2; // Latest reading (1200..3500)
                                                                y_sensor = ScaleMq3ToBandY(temp2); // Scaled to 18..59

                                                                if ((1 < plot_x) && (plot_x < 120) && (17 < y_sensor) && (y_sensor < 60))
                                                                {
                                                                    LcdSetDot(plot_x,(64 - y_sensor));
                                                                } 
                                                                plot_x++;

                                                                
                                                            }
                                                            
                                                        }                     
                
                
                  stanje= START;
                break;
            case FOTOOTPORNIK:
                
                break;
            case PIRSENZOR:
                
                break;
            case MOTORSERVO:
                
                break;
             
             
             
           
        }
		/*GLCD_Rectangle(3,3,120,46);
		GLCD_Rectangle(60,47,113,57);
        
	    GoToXY(0,6);
        GLCD_Printf ("X=");
        GoToXY(9,6);
        Write_GLCD(X);
	        
		GoToXY(0,7);
        GLCD_Printf ("Y=");
        GoToXY(9,7);
        Write_GLCD(Y);
        
        if ((1<X)&&(X<120)&& (17<Y)&&(Y<60))
        LcdSetDot(X,64-Y);

        if ((59<X)&&(X<111)&& (6<Y)&&(Y<15))
            {  
             
          	  GLCD_ClrScr();
            }
     */
	}//while

}//main

			
		
												
