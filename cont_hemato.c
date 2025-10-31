Aquí tienes un código en C para implementar un contador hematológico con 8 pulsadores usando el PIC16F877A:

```c
#include <16F877A.h>
#use delay(crystal=20MHz)
#fuses HS, NOWDT, NOPROTECT, NOPUT, NOBROWNOUT, NOLVP

// Definición de pulsadores
#define BTN_RESET   PIN_B0
#define BTN_1       PIN_B1
#define BTN_2       PIN_B2
#define BTN_3       PIN_B3
#define BTN_4       PIN_B4
#define BTN_5       PIN_B5
#define BTN_6       PIN_B6
#define BTN_7       PIN_B7

// Variables globales
int16 contadores[8] = {0,0,0,0,0,0,0,0};
int16 total_pulsaciones = 0;
float porcentajes[8] = {0,0,0,0,0,0,0,0};

// Función para calcular porcentajes
void calcular_porcentajes() {
    if(total_pulsaciones > 0) {
        for(int i = 0; i < 8; i++) {
            porcentajes[i] = (contadores[i] * 100.0) / total_pulsaciones;
        }
    }
}

// Función para resetear contadores
void resetear_contadores() {
    for(int i = 0; i < 8; i++) {
        contadores[i] = 0;
        porcentajes[i] = 0;
    }
    total_pulsaciones = 0;
}

// Función para mostrar resultados (debes implementar según tu display)
void mostrar_resultados() {
    // Aquí implementa la visualización en tu display
    // Ejemplo usando puerto serial:
    printf("\n--- Contador Hematológico ---\n");
    for(int i = 0; i < 8; i++) {
        printf("Pulsador %d: %Lu pulsaciones (%.2f%%)\n", 
               i+1, contadores[i], porcentajes[i]);
    }
    printf("Total: %Lu pulsaciones\n", total_pulsaciones);
}

void main() {
    // Configuración de puertos
    set_tris_b(0xFF);    // Puerto B como entrada
    set_tris_d(0x00);    // Puerto D como salida (ejemplo para display)
    
    // Inicialización
    printf("Sistema Iniciado...\n");
    
    while(TRUE) {
        // Monitoreo de pulsadores
        if(!input(BTN_RESET)) {
            resetear_contadores();
            printf("Contadores reseteados\n");
            delay_ms(500); // Anti-rebote
        }
        
        // Detección de pulsaciones en los 8 botones
        for(int i = 0; i < 8; i++) {
            if(!input(BTN_1 + i)) {
                contadores[i]++;
                total_pulsaciones++;
                calcular_porcentajes();
                printf("Pulsador %d: %Lu\n", i+1, contadores[i]);
                delay_ms(300); // Anti-rebote
            }
        }
        
        // Mostrar resultados cada 5 segundos
        mostrar_resultados();
        delay_ms(5000);
    }
}
```

Características del código:

1. 8 Pulsadores de Conteo:
   · Usan el Puerto B (pines B1-B7 + B0 como reset)
   · Cada pulsador incrementa su contador individual
2. Pulsador de Reset:
   · Pin B0
   · Reinicia todos los contadores y porcentajes
3. Cálculo de Porcentajes:
   · Calcula el porcentaje de cada pulsador respecto al total
   · Usa variables float para precisión
4. Anti-rebote:
   · Implementa delays para evitar lecturas múltiples
5. Visualización:
   · Usa comunicación serial para mostrar resultados
   · Puede adaptarse a LCD o display específico

Para usar con hardware real:

1. Conexiones:
   · Pulsadores entre pines B0-B7 y GND
   · Resistores pull-up en todos los pulsadores
   · Cristal de 20MHz en pines 13-14
2. Mejoras opcionales:
   · Agregar display LCD
   · Implementar interrupciones para mejor respuesta
   · Agregar memoria EEPROM para guardar conteos
   · Implementar modo sleep para ahorrar energía

Nota: Este código es una base. Deberás adaptarlo según tu hardware específico y método de visualización. Para usar con un display real, necesitarás implementar las funciones de control específicas en la función mostrar_resultados().
