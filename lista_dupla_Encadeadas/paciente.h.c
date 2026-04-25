#ifndef PACIENTE_H
#define PACIENTE_H

typedef struct Paciente {
    int id;
    char nome[50];
    int prioridade;
    struct Paciente* previous;
    struct Paciente* next;
} Paciente;

typedef struct ListaPacientes {
    Paciente* head;
    Paciente* tail;
    int size;
} ListaPacientes;

ListaPacientes* criar_lista();
void liberar_lista(ListaPacientes* lista);
void inserir_emergencia(ListaPacientes* lista, int id, const char* nome);
void inserir_triagem(ListaPacientes* lista, int id, const char* nome);
Paciente* atender_paciente(ListaPacientes* lista);
int remover_paciente_id(ListaPacientes* lista, int id);
void imprimir_auditoria(ListaPacientes* lista);

#endif