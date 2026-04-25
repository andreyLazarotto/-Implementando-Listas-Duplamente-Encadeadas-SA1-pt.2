#include <stdio.h>
#include "paciente.h"

int main() {
    ListaPacientes* lista = criar_lista();

    inserir_triagem(lista, 101, "Alice");
    inserir_triagem(lista, 102, "Bob");
    inserir_emergencia(lista, 103, "Carlos");
    inserir_triagem(lista, 104, "Diana");

    imprimir_auditoria(lista);

    Paciente* atendido = atender_paciente(lista);
    if (atendido) free(atendido);

    remover_paciente_id(lista, 102);

    imprimir_auditoria(lista);

    liberar_lista(lista);
    return 0;
}