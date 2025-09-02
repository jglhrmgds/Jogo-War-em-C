#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Territorio
{
    char Nome[30];
    char Cor[10];
    int Tropas;

};

void CadastroDeTerritorios(struct Territorio territorios[], int tamanho){
    printf("--- CADASTRO DE TERRITORIOS ---\n");
    for (int i = 0; i < tamanho; i++)
    {
        printf("--- Cadastrando o territorio %d ---\n", i + 1);
        printf("Digite o nome do Territorio: ");
        scanf("%s", territorios[i].Nome);

        printf("Digite a cor do Territorio: " );
        scanf("%s", territorios[i].Cor);

        printf("Digite o numero de tropas do Territorio: ");
        scanf("%d", &territorios[i].Tropas);

        printf("\n");
    }
    printf("Cadastro concluído com sucesso!\n");
}

void AtualizarMapa(struct Territorio territorios[], int tamanho){
    printf("================================\n");
    printf("       MAPA ATUAL DO MUNDO      \n");
    printf("================================\n");

    for (int i = 0; i < tamanho; i++)
    {
        printf("TERRITORIO %d:\n", i + 1);
        printf("  - Nome: %s\n", territorios[i].Nome);
        printf("  - Cor: %s\n", territorios[i].Cor);
        printf("  - Tropas: %d\n", territorios[i].Tropas);
        printf("\n");
    }
}

void Ataque(struct Territorio territorios[], int ataque, int defesa){
    int resultadoAtq = (rand() % 6) + 1;
    int resultadoDfs = (rand() % 6) + 1;
    printf("O atacante %s rolou um dado e tirou: %d\n", territorios[ataque].Nome, resultadoAtq);
    printf("O defensor %s rolou um dado e tirou: %d\n", territorios[defesa].Nome, resultadoDfs);

    if (resultadoAtq > resultadoDfs)
    {
        printf("VITORIA DO ATAQUE! O defensor perdeu 1 tropa\n");
        territorios[defesa].Tropas -= 1;
    } else
    {
        printf("VITORIA DA DEFESA! Nada acontece...\n");
    }
    
    if (territorios[defesa].Tropas == 0)
    {
        printf("CONQUISTA! Agora o território %s pertence ao exército %s!\n", territorios[defesa].Nome, territorios[ataque].Cor);
        strcpy(territorios[defesa].Cor, territorios[ataque].Cor);
        territorios[defesa].Tropas += 1;
        territorios[ataque].Tropas -= 1;
    }
    
    
}

int main(){
    struct Territorio territorios[5];

    CadastroDeTerritorios(territorios, 5);
    AtualizarMapa(territorios, 5);

    int ataque, defesa;

    while (1)
    {
        printf("--- FASE DE ATAQUE ---\n");
        printf("Escolha o exército atacante (1 a 5, 0 para sair): ");
        scanf("%d", &ataque);

        if (ataque == 0)
            break;

        if (ataque < 1 || ataque > 5) {
            printf("Escolha inválida! Tente novamente.\n");
            continue;
        }

        printf("Escolha o exército defensor (1 a 5): ");
        scanf("%d", &defesa);

        if (defesa < 1 || defesa > 5) {
            printf("Escolha inválida! Tente novamente.\n");
            continue;
        }

        // Ajusta para índices do array (0 a 4)
        Ataque(territorios, ataque - 1, defesa - 1);
        AtualizarMapa(territorios, 5);
    }

    return 0;
}

