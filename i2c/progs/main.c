/*
 * Gemaakt voor PEE30
 * Auteur: VersD
 * Datum: 30/09/2020
 */
#include <msp430.h>
#include <stdint.h>

unsigned char pointerAdres;          //bevat adres van te lezen/schrijven 'register'
unsigned char *pData = &pointerAdres;

#define AANTAL_REGISTERS 32
volatile uint16_t registers[AANTAL_REGISTERS] = {0};  //32x 16bits registers maken

volatile unsigned char rxctr=0;

enum {NIETS, POINTER, REGSCHRIJVEN, REGLEZEN} toestand;

//Deze functie initialiseert de boel
void Setup(void);

int main(void)
{
  WDTCTL = WDTPW + WDTHOLD;                 // Stop WDT

  P1SEL |= BIT6 + BIT7;                     // Assign I2C pins to USCI_B0
  P1SEL2|= BIT6 + BIT7;                     // Assign I2C pins to USCI_B0

  Setup();
  toestand = NIETS;

  while(1){

  }
}

/*
 * Deze interrupt is beide voor RXIFG en TXIFG.
 * Dus vlaggetjes bekijken om te zien wat er gebeurd
 */
#pragma vector = USCIAB0TX_VECTOR
__interrupt void USCIAB0TX_ISR(void)
{
    /*
     * leesactie vanuit master
     * slave moet data sturen
     */
    if(IFG2 & UCB0TXIFG)
    {
        //data lezen uit pointer register
        if(toestand == REGLEZEN)
        {
            UCB0TXBUF = *pData;   //pRxData wijst naar registers[pointerAdres]
            pData++;              //volgende byte ophalen
        }

    }

    /**
     * schrijfactie vanuit master
     * slave moet data ontvangen
     */
    if(IFG2 & UCB0RXIFG)
    {
        if(toestand==POINTER && rxctr==0)
        {
            pointerAdres = UCB0RXBUF;       // eerste byte is altijd pointer adres (welk register)
            if(pointerAdres >= AANTAL_REGISTERS)
            {
                //todo:stuur nack
                toestand=NIETS;
            }
            rxctr++;                 //aantal bytes bij houden.
            pData = (uint8_t *)&registers[pointerAdres];  //pointer laten wijzen naar juiste register
        }else{
            //RX vlaggetje maar niet 1e keer, dus
            //nu toestand=REGSCHRIJVEN;

            //master wilt schrijven naar register
            //dus data schrijven en plek ophogen.
            *pData = UCB0RXBUF;
            pData++;
        }



    }



}

/*
 * Hier krijgen we de start/stop condities
 */
#pragma vector = USCIAB0RX_VECTOR
__interrupt void USCIAB0RX_ISR(void)
{

    //start signaal ontvangen
    if(UCB0STAT & UCSTTIFG)
    {
        switch(toestand)
        {
            case NIETS:
                //boel resetten voordat we (opnieuw) beginnen
                rxctr=0;
                toestand=POINTER;
                break;
            case POINTER:
                //Start signaal in toestand pointer betekent repeated start (dus master wilt schrijven)
                toestand= REGLEZEN;
                break;
            }
    }

    //stop signaal, klaar met transactie
    if(UCB0STAT & UCSTPIFG)
    {
           toestand=NIETS;
    }


    UCB0STAT &= ~(UCSTPIFG + UCSTTIFG);       // Clear interrupt flags

}

void Setup(void)
{
  __disable_interrupt();
  UCB0CTL1 |= UCSWRST;                    // reset
  UCB0CTL0 = UCMODE_3 + UCSYNC;           // I2C Slave, synchronous mode
  UCB0I2COA = 0x48;                       // eigen slave adres is  048h
  UCB0CTL1 &= ~UCSWRST;                   // reset uit
  UCB0I2CIE |= UCSTPIE + UCSTTIE;         // detectie voor start en stop
  IE2 |= UCB0RXIE | UCB0TXIE;             // interrupts aan
  rxctr = 0;                              // rx teller naar 0
  __enable_interrupt();
}


