#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*** CLASE BASE (Abstracta) ***/

// Declaración adelantada (Forward declaration)
typedef struct driver_card_reader_t driver_card_reader_t;

// Definición de la VTable
typedef struct driver_card_reader_vtable_t {
    bool (*is_card)(driver_card_reader_t const * const self);
    void const * (*read_card)(driver_card_reader_t const * const self);
} driver_card_reader_vtable_t;

// Estructura de la clase base
struct driver_card_reader_t {
    driver_card_reader_vtable_t const * vptr;
};

// Implementación de métodos base (por defecto)
static bool base_is_card(driver_card_reader_t const * self) { (void)self; return false; }
static void const * base_read_card(driver_card_reader_t const * self) { (void)self; return NULL; }

// VTable GLOBAL de la clase base
static const driver_card_reader_vtable_t driver_card_reader_vtable = {
    .is_card = base_is_card,
    .read_card = base_read_card
};

// Constructor base
void driver_card_reader_ctor(driver_card_reader_t * const self) {
    self->vptr = &driver_card_reader_vtable;
}

// Funciones para llamar a los métodos virtuales
bool is_card_vcall(driver_card_reader_t const * const self) {
    return self->vptr->is_card(self);
}

void const * read_card_vcall(driver_card_reader_t const * const self) {
    return self->vptr->read_card(self);
}





/*** CLASE DERIVADA 1: Lector por Inserción ***/

typedef struct card_insert_reader_t {
    driver_card_reader_t super; // La herencia es el primer miembro
} card_insert_reader_t;

// Métodos específicos sobrescritos
static bool insert_is_card(driver_card_reader_t const * self) { (void)self; return true; }
static void const * insert_read_card(driver_card_reader_t const * self) { (void)self; return "Datos de Tarjeta por Inserción"; }

// VTable de la clase derivada 1
static const driver_card_reader_vtable_t card_insert_reader_vtable = {
    .is_card = insert_is_card,
    .read_card = insert_read_card
};

// Constructor derivado 1
void card_insert_reader_ctor(card_insert_reader_t * const self) {
    driver_card_reader_ctor(&self->super); // 1. Llamar al constructor base
    self->super.vptr = &card_insert_reader_vtable; // 2. Sobrescribir el vptr
}





/*** CLASE DERIVADA 2: Lector Motorizado ***/

typedef struct card_motor_reader_t {
    driver_card_reader_t super;
} card_motor_reader_t;

// Métodos específicos sobrescritos
static bool motor_is_card(driver_card_reader_t const * self) { (void)self; return true; }
static void const * motor_read_card(driver_card_reader_t const * self) { (void)self; return "Datos de Tarjeta Motorizada"; }

// VTable de la clase derivada 2
static const driver_card_reader_vtable_t card_motor_reader_vtable = {
    .is_card = motor_is_card,
    .read_card = motor_read_card
};

// Constructor derivado 2
void card_motor_reader_ctor(card_motor_reader_t * const self) {
    driver_card_reader_ctor(&self->super);
    self->super.vptr = &card_motor_reader_vtable;
}

// Métodos exclusivos de esta clase (no polimórficos)
void eject_card(card_motor_reader_t const * const self) {
    (void)self;
    printf("  -> Expulsando tarjeta del lector motorizado...\n");
}

void gobble_card(card_motor_reader_t const * const self) {
    (void)self;
    printf("  -> Tragando tarjeta en el lector motorizado...\n");
}





/*** MAIN (Ejecución) ***/

int main() {
    printf("Initialization");

    // Objetos derivados
    card_insert_reader_t *insert_reader = malloc(sizeof(card_insert_reader_t));
    card_motor_reader_t *motor_reader = malloc(sizeof(card_motor_reader_t));

    // Construir los objetos derivados (inicializan sus campos)
    card_insert_reader_ctor(insert_reader);
    card_motor_reader_ctor(motor_reader);

    // Cosntrucción de la lista de punteros a la clase base con los objetos derivados (Polimorfismo)
    driver_card_reader_t *card_readers[2] = {
        (driver_card_reader_t *)insert_reader,
        (driver_card_reader_t *)motor_reader
    };

    // Operaciones polimórficas
    printf("Card reader\n");
    if (is_card_vcall(card_readers[0])) {
        printf("  Data read: %s\n", (char const *)read_card_vcall(card_readers[0]));
    }

    printf("\nMotor reader\n");

    // Downcasting para llamar a los métodos propios
    gobble_card((card_motor_reader_t *)card_readers[1]);

    if (is_card_vcall(card_readers[1])) {
        printf("  Data reead: %s\n", (char const *)read_card_vcall(card_readers[1]));
    }

    eject_card((card_motor_reader_t *)card_readers[1]);

    // Liberar memoria
    free(insert_reader);
    free(motor_reader);

    return 0;
}