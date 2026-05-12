#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_PALAVRA 50
#define MAX_TENTATIVAS 6

// Função para escolher uma palavra aleatória de um arquivo
char* escolher_palavra(const char* nome_arquivo) {
    FILE* f = fopen(nome_arquivo, "r");
    if (!f) {
        printf("Erro ao abrir o arquivo %s!\n", nome_arquivo);
        exit(1);
    }

    char linha[MAX_PALAVRA];
    char* palavras = NULL;
    int count = 0;

    // Conta quantas palavras tem no arquivo
    while (fgets(linha, sizeof(linha), f)) {
        if (strlen(linha) > 1) count++;
    }

    if (count == 0) {
        fclose(f);
        printf("Arquivo vazio!\n");
        exit(1);
    }

    rewind(f);  // Volta para o início do arquivo

    // Escolhe uma palavra aleatória
    int indice = rand() % count;
    int i = 0;

    while (fgets(linha, sizeof(linha), f)) {
        if (i == indice) {
            linha[strcspn(linha, "\n")] = 0;  // Remove o \n
            palavras = strdup(linha);
            break;
        }
        i++;
    }

    fclose(f);
    return palavras;
}

// Função principal do jogo da forca
void forca() {
    printf("\nEscolha o tema:\n");
    printf("1 - Frutas\n");
    printf("2 - Animais\n");
    printf("3 - Paises\n");
    printf("Opcao: ");

    int op;
    scanf("%d", &op);
    getchar();  // Limpa o buffer

    const char* arquivo = NULL;
    if (op == 1) arquivo = "frutas.txt";
    else if (op == 2) arquivo = "animais.txt";
    else if (op == 3) arquivo = "pais.txt";
    else {
        printf("Opcao invalida!\n");
        return;
    }

    char* palavra = escolher_palavra(arquivo);
    if (!palavra) return;

    int tamanho = strlen(palavra);
    char escondida[MAX_PALAVRA];
    memset(escondida, '_', tamanho);
    escondida[tamanho] = '\0';

    int erros = 0;
    char letras_usadas[52] = "";
    char letra;

    printf("\n=== JOGO DA FORCA ===\n");

    while (erros < MAX_TENTATIVAS && strchr(escondida, '_') != NULL) {
        printf("\nPalavra: %s\n", escondida);
        printf("Erros: %d/%d\n", erros, MAX_TENTATIVAS);
        printf("Letras usadas: %s\n", letras_usadas);

        printf("Digite uma letra: ");
        scanf(" %c", &letra);
        letra = tolower(letra);

        // Verifica se já usou essa letra
        if (strchr(letras_usadas, letra) != NULL) {
            printf("Voce ja usou essa letra!\n");
            continue;
        }

        strncat(letras_usadas, &letra, 1);

        int acertou = 0;
        for (int i = 0; i < tamanho; i++) {
            if (palavra[i] == letra) {
                escondida[i] = letra;
                acertou = 1;
            }
        }

        if (!acertou) {
            erros++;
        }
    }

    if (strchr(escondida, '_') == NULL) {
        printf("\nVOCE GANHOU! A palavra era: %s\n", palavra);
    } else {
        printf("\nPERDEU! A palavra era: %s\n", palavra);
    }

    free(palavra);
}

int main() {
    srand(time(NULL));  // Inicializa gerador de números aleatórios

    int opcao;

    while (1) {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Jogar (Frutas)\n");
        printf("2 - Jogar (Animais)\n");
        printf("3 - Jogar (Paises)\n");
        printf("4 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 4) {
            printf("Saindo...\n");
            break;
        }

        if (opcao >= 1 && opcao <= 3) {
            forca();  // A função forca() agora pede o tema novamente (melhor UX)
        } else {
            printf("Opcao invalida!\n");
        }
    }

    return 0;
}

