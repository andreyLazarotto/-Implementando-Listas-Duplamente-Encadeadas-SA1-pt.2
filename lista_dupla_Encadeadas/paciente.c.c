#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "paciente.h"

ListaPacientes* criar_lista() {
    ListaPacientes* lista = (ListaPacientes*) malloc(sizeof(ListaPacientes));
    if (!lista) exit(1);
    lista->head = NULL;
    lista->tail = NULL;
    lista->size = 0;
    return lista;
}

void liberar_lista(ListaPacientes* lista) {
    Paciente* atual = lista->head;
    while (atual) {
        Paciente* tmp = atual;
        atual = atual->next;
        free(tmp);
    }
    free(lista);
}

void inserir_emergencia(ListaPacientes* lista, int id, const char* nome) {
    Paciente* novo = (Paciente*) malloc(sizeof(Paciente));
    if (!novo) exit(1);
    novo->id = id;
    strcpy(novo->nome, nome);
    novo->prioridade = 1;
    novo->previous = NULL;
    novo->next = lista->head;
    if (lista->head) lista->head->previous = novo;
    lista->head = novo;
    if (!lista->tail) lista->tail = novo;
    lista->size++;
}

void inserir_triagem(ListaPacientes* lista, int id, const char* nome) {
    Paciente* novo = (Paciente*) malloc(sizeof(Paciente));
    if (!novo) exit(1);
    novo->id = id;
    strcpy(novo->nome, nome);
    novo->prioridade = 2;
    novo->next = NULL;
    novo->previous = lista->tail;
    if (lista->tail) lista->tail->next = novo;
    lista->tail = novo;
    if (!lista->head) lista->head = novo;
    lista->size++;
}

Paciente* atender_paciente(ListaPacientes* lista) {
    if (!lista->head) return NULL;
    Paciente* removido = lista->head;
    lista->head = removido->next;
    if (lista->head) lista->head->previous = NULL;
    else lista->tail = NULL;
    removido->next = NULL;
    removido->previous = NULL;
    lista->size--;
    return removido;
}

int remover_paciente_id(ListaPacientes* lista, int id) {
    Paciente* atual = lista->head;
    while (atual) {
        if (atual->id == id) {
            if (atual->previous) atual->previous->next = atual->next;
            else lista->head = atual->next;
            if (atual->next) atual->next->previous = atual->previous;
            else lista->tail = atual->previous;
            free(atual);
            lista->size--;
            return 1;
        }
        atual = atual->next;
    }
    return 0;
}

void imprimir_auditoria(ListaPacientes* lista) {
    Paciente* atual = lista->head;
    while (atual) {
        printf("ID: %d | Nome: %s | Prioridade: %d\n", atual->id, atual->nome, atual->prioridade);
        atual = atual->next;
    }
    atual = lista->tail;
    while (atual) {
        printf("ID: %d | Nome: %s | Prioridade: %d\n", atual->id, atual->nome, atual->prioridade);
        atual = atual->previous;
    }
}