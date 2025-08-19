#include <avr/io.h>
#include <util/delay.h>

// Таблица для полного шага (4 шага)
uint8_t step_table[4] = {
    (1 << PD2), // IN1
    (1 << PD3), // IN2
    (1 << PD4), // IN3
    (1 << PD5)  // IN4
};

void step_motor(int steps) {
    uint8_t dir = (steps > 0) ? 1 : -1;   // направление
    steps = (steps > 0) ? steps : -steps;

    static uint8_t pos = 0; // текущая позиция в таблице

    for (int i = 0; i < steps; i++) {
        pos += dir;
        if (pos > 3) 
            pos = 0;
        else if (pos < 0) 
            pos = 3;

        PORTD &= ~((1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5));

        // Включаем нужную катушку
        PORTD |= step_table[pos];

        _delay_ms(3);
    }
}

int main(void) 
{
    DDRD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5);

    while (1) 
    {
        step_motor(2048);   // 2048 шагов вперед (один полный оборот)

        _delay_ms(500);
    }
}
