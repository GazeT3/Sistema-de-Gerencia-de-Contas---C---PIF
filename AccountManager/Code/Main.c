#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int numeroConta;
    char nome[50];
    double saldo;
    int status; 
} Cliente;

void cadastrarCliente(FILE *arquivo);
void acessarCliente(FILE *arquivo);
void atualizarSaldo(FILE *arquivo);
void excluirCliente(FILE *arquivo);
void listarClientes(FILE *arquivo);

int main() {
    FILE *arquivo;
    int opcao;

    arquivo = fopen("ContasSalvas.dat", "rb+");
    
    if (arquivo == NULL) {
        arquivo = fopen("ContasSalvas.dat", "wb+");
        if (arquivo == NULL) {
            printf("Erro ao criar o arquivo.\n");
            return 1;
        }
    }

    do {
        printf("==============Menu==============\n");
        printf("1. Cadastrar cliente\n");
        printf("2. Acessar perfil de cliente\n");
        printf("3. Atualizar o saldo\n");
        printf("4. Excluir conta\n");
        printf("5. Listar todos os clientes\n");
        printf("6. Encerrar\n");
        printf("Escolha uma opcao: ");
        scanf(" %d", &opcao);

        switch (opcao) {
            case 1: cadastrarCliente(arquivo); break;
            case 2: acessarCliente(arquivo); break;
            case 3: atualizarSaldo(arquivo); break;
            case 4: excluirCliente(arquivo); break;
            case 5: listarClientes(arquivo); break;
            case 6: printf("Encerrando o sistema...\n"); break;
            default: printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 6);

    fclose(arquivo);
    return 0;
}

void cadastrarCliente(FILE *arquivo) {
    Cliente c;
    int posicao;

    printf("Digite a posicao (numero da conta) onde deseja cadastrar (1 a 100): ");
    scanf("%d", &posicao);
    
    if (scanf("%d", &posicao) != 1) {         //se o scanf falhar entra no if
            printf("Entrada invalida\n");
            
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            
            return;
        }

    if(posicao<1 || posicao>100){
        printf("Posicao invalida.\n");
        return;
    }

    c.numeroConta = posicao;
    printf("Digite o nome do cliente: ");
    getchar(); 
    fgets(c.nome, 50, stdin);
    c.nome[strcspn(c.nome, "\n")] = 0; 

    printf("Digite o saldo inicial: ");
    scanf("%lf", &c.saldo);
    c.status = 1;

    fseek(arquivo, (posicao - 1) * sizeof(Cliente), SEEK_SET);
    
    fwrite(&c, sizeof(Cliente), 1, arquivo);
    printf("Cliente cadastrado com sucesso na posicao %d!\n", posicao);
}

void acessarCliente(FILE *arquivo) {
    Cliente c;
    int numeroConta;

    printf("Digite o numero da conta para consulta: ");
    scanf(" %d", &numeroConta);

    fseek(arquivo, (numeroConta - 1) * sizeof(Cliente), SEEK_SET);
    
    fread(&c, sizeof(Cliente), 1, arquivo);

    if (c.status == 1 && c.numeroConta == numeroConta) {
        printf("\n--- Dados da Conta %d ---\n", c.numeroConta);
        printf("Nome: %s\n", c.nome);
        printf("Saldo: R$ %.2lf\n", c.saldo);
    } else {
        printf("\nConta nao encontrada ou inativa nesta posicao.\n");
    }
}

void atualizarSaldo(FILE *arquivo) {
    Cliente c;
    int numeroConta;
    double valor;

    printf("Digite o numero da conta para atualizar o saldo: ");
    scanf(" %d", &numeroConta);

    fseek(arquivo, (numeroConta - 1) * sizeof(Cliente), SEEK_SET);
    fread(&c, sizeof(Cliente), 1, arquivo);

    if (c.status == 1 && c.numeroConta == numeroConta) {
        printf("Saldo atual: R$ %.2lf\n", c.saldo);
        printf("Digite o valor para adicionar (positivo) ou subtrair (negativo): ");
        scanf(" %lf", &valor);
        
        c.saldo += valor;

        fseek(arquivo, (numeroConta - 1) * sizeof(Cliente), SEEK_SET);
        fwrite(&c, sizeof(Cliente), 1, arquivo);
        
        printf("Saldo atualizado com sucesso! Novo saldo: R$ %.2lf\n", c.saldo);
    } else {
        printf("Conta nao encontrada ou inativa.\n");
    }
}

void excluirCliente(FILE *arquivo) {
    Cliente c;
    int numeroConta;

    printf("Digite o numero da conta que deseja encerrar: ");
    scanf(" %d", &numeroConta);

    fseek(arquivo, (numeroConta - 1) * sizeof(Cliente), SEEK_SET);
    fread(&c, sizeof(Cliente), 1, arquivo);

    if (c.status == 1 && c.numeroConta == numeroConta) {
        c.status = 0;
        c.saldo = 0.0;
        strcpy(c.nome, "");

        fseek(arquivo, (numeroConta - 1) * sizeof(Cliente), SEEK_SET);
        fwrite(&c, sizeof(Cliente), 1, arquivo);
        
        printf("Conta encerrada com sucesso.\n");
    } else {
        printf("Conta nao encontrada ou ja inativa.\n");
    }
}

void listarClientes(FILE *arquivo) {
    Cliente c;

    rewind(arquivo);

    printf("\n--- Lista de Clientes Ativos ---\n");
    printf("%-10s %-30s %-15s\n", "Conta", "Nome", "Saldo (R$)");
    printf("----------------------------------------------------------\n");

    while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {
        if (c.status == 1) {
            printf("%-10d %-30s %-15.2lf\n", c.numeroConta, c.nome, c.saldo);
        }
    }
}