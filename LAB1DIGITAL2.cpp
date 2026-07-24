//*********************************************************
//Universidad del Valle de Guatemala
//BE3029 Electrónica Digital 2
//LABORATORIO 1
//Skarleth Anneth Ramon Martinez 24102
//*********************************************************

//******************************************************************
// Librerías
//******************************************************************

#include <Arduino.h>
#include <stdint.h>


//******************************************************************
// Definición de pines
//******************************************************************

// LEDs
#define LedR 26
#define LedA 25
#define LedY 33
#define LedV 32

// Botones
#define btnUP   5    // Pull-up externo: incrementar
#define btnDOWN 18   // Pull-down externo: decrementar
#define btnEX   19   // Pull-up interno: cambiar modo


//******************************************************************
// Variables globales
//******************************************************************
//uint8 a de 0 a 255
uint8_t contador = 0;

// modo 0 = contador de decadas
// modo 1 = contador binario
uint8_t modo = 0;


//******************************************************************
// Funciones
//******************************************************************
// declaramos las funciones antes de usarlas
void mostrarSecuencia(uint8_t posicion); //para ver cual led se enciende
void mostrarBinario(uint8_t numero); // convierte el numero a binario 
void mostrarContador(void); //revisa el modo
bool botonPresionado(uint8_t pin, uint8_t nivelActivo); // revisa si el boton esta presionado
//void no devuelve resultado 

//******************************************************************
// Configuración inicial
//******************************************************************

void setup()
{
  // LEDs como salidas
  pinMode(LedR, OUTPUT);
  pinMode(LedA, OUTPUT);
  pinMode(LedY, OUTPUT);
  pinMode(LedV, OUTPUT);

  // Botones como entradas
  pinMode(btnUP, INPUT);          // Pull-up externo
  pinMode(btnDOWN, INPUT);        // Pull-down externo
  pinMode(btnEX, INPUT_PULLUP);   // Pull-up interno

  // Inicia con todos los LEDs apagados
  contador = 0;
  mostrarContador();
}


//******************************************************************
// Loop principal
//******************************************************************

void loop()
{
  //***************************************************************
  // Cambiar de modo
  // Pull-up al presionar se lee LOW
  //***************************************************************

  if (botonPresionado(btnEX, LOW))
  {
    if (modo == 0)
    {
      modo = 1;
    }
    else
    {
      modo = 0;
    }

    // Cada cambio de modo inicia en 0
    contador = 0;
    mostrarContador();
  }


  //***************************************************************
  // Incrementar
  // Pull-up externo al presionar se lee LOW
  //***************************************************************

  if (botonPresionado(btnUP, LOW))
  {
    if (modo == 0)
    {
      // Al inicio pasa al primer LED.
      // Después del último vuelve al primero.
      if (contador == 0 || contador == 4)
      {
        contador = 1; //para que el ultimo led vuelva al primero
      }
      else
      {
        contador++;
      }
    }
    else
    {
      // Contador binario de 0 a 15
      contador++;

      if (contador > 15)
      {
        contador = 0;
      }
    }

    mostrarContador();
  }


  //***************************************************************
  // Decrementar
  // Pull-down externo al presionar se lee HIGH
  //***************************************************************

  if (botonPresionado(btnDOWN, HIGH))
  {
    if (modo == 0)
    {
      // Al inicio pasa al último LED.
      // Desde el primer LED vuelve al último.
      if (contador == 0 || contador == 1)
      {
        contador = 4;
      }
      else
      {
        contador--; // para que vaya de 15 a 0 y de 0 a 15
      }
    }
    else
    {
      // Contador binario circular
      if (contador == 0)
      {
        contador = 15;
      }
      else
      {
        contador--;
      }
    }

    mostrarContador();
  }
}


//******************************************************************
// Mostrar el contador según el modo seleccionado
//******************************************************************

void mostrarContador(void)
{
  if (modo == 0)
  {
    mostrarSecuencia(contador);
  }
  else
  {
    mostrarBinario(contador);
  }
}


//******************************************************************
// Modo contador de decadas: un LED encendido a la vez
//******************************************************************

void mostrarSecuencia(uint8_t posicion)
{
  // Apagar primero todos los LEDs
  digitalWrite(LedR, LOW);
  digitalWrite(LedA, LOW);
  digitalWrite(LedY, LOW);
  digitalWrite(LedV, LOW);

  // La posición 0 deja todos apagados
  if (posicion == 1)
  {
    digitalWrite(LedR, HIGH);
  }
  else if (posicion == 2)
  {
    digitalWrite(LedA, HIGH);
  }
  else if (posicion == 3)
  {
    digitalWrite(LedY, HIGH);
  }
  else if (posicion == 4)
  {
    digitalWrite(LedV, HIGH);
  }
}


//******************************************************************
// Modo binario de 0 a 15
//******************************************************************

void mostrarBinario(uint8_t numero)
{
  digitalWrite(LedR, numero & 1);
  digitalWrite(LedA, (numero >> 1) & 1);
  digitalWrite(LedY, (numero >> 2) & 1);
  digitalWrite(LedV, (numero >> 3) & 1);
}


//******************************************************************
// Lectura de botones 
//******************************************************************

bool botonPresionado(uint8_t pin, uint8_t nivelActivo)
{
  if (digitalRead(pin) == nivelActivo)
  {
    delay(30);

    // Confirmar que el botón sigue presionado
    if (digitalRead(pin) == nivelActivo)
    {
      // Esperar a que el botón sea liberado
      while (digitalRead(pin) == nivelActivo)
      {
        delay(1);
      }

      delay(30);
      return true;
    }
  }

  return false;
}