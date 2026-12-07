#include <stdio.h>
#include <stdlib.h>

void calculadora();
float calcular_desconto(float total_bruto);

// Função de cálculo do desconto
float calcular_desconto(float total_bruto) {
    float desconto = 0.0f;

    if (total_bruto >= 100.00f) {
        desconto = total_bruto * 0.15f; 
    } else if (total_bruto >= 60.00f) {
        desconto = total_bruto * 0.10f; 
    } else if (total_bruto >= 30.00f) {
        desconto = total_bruto * 0.05f; 
    } else {
        desconto = 0.0f; 
    }

    return desconto;
}

int main() {
    int opcao_menu;

// Acumuladores globais da sessão
    int sessao_total_pedidos = 0;
    int sessao_total_itens = 0;
    float sessao_faturamento_bruto = 0.0f;
    float sessao_descontos_totais = 0.0f;
    float sessao_faturamento_final = 0.0f;

    do {
// Menu Principal
        printf("\n========================================\n");
        printf("            CANTINA NozMoçada           \n");
        printf("========================================\n");
        printf("1 - Novo Pedido\n");
        printf("2 - Calculadora Rápida\n");
        printf("3 - Simular Desconto\n");
        printf("4 - Relatório da Sessão\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        
// Validação de entrada do Menu
        if (scanf("%d", &opcao_menu) != 1) {
            printf("\n[ERRO] Entrada inválida! Digite apenas números.\n");
            while (getchar() != '\n');
            opcao_menu = -1;
            continue;
        }
        
        
// Limpa o buffer do enter
        while (getchar() != '\n');

        if (opcao_menu == 1) {
            
            
//NOVO PEDIDO
            char nome[50];
            int escolha;
            int quantidade;
            int opcao_continuar;
            float pedido_total_bruto = 0.0f;
            int pedido_total_itens = 0;
            
            printf("\nDigite seu nome completo: ");
            fgets(nome, 50, stdin);
            system("clear");
            do {
                float preco_unitario = 0.0f;
                
// Cardápio com repetição caso o produto seja inválido (ex: 20)
                int produto_valido = 0;
                do {
                    printf("\n----------CARDÁPIO----------\n");
                    printf("1 - Sanduíche R$ 12,00\n");
                    printf("2 - Refrigerante R$ 6,00\n");
                    printf("3 - Suco R$ 8,00\n");
                    printf("4 - Salgado R$ 7,00\n");
                    printf("5 - Café R$ 4,00\n");
                    printf("Digite o codigo do produto: ");
                    
                    if (scanf("%d", &escolha) != 1) {
                        printf("\nERRO Código inválido! Digite um número de 1 a 5.\n");
                        while (getchar() != '\n');
                        continue;
                    }
                    while (getchar() != '\n');

                    switch(escolha) {
                        case 1:
                            printf("Você escolheu o Sanduíche.\n");
                            preco_unitario = 12.00f; 
                            produto_valido = 1;
                            break;
                        
                        case 2: 
                            printf("Você escolheu o Refrigerante.\n");
                            preco_unitario = 6.00f; 
                            produto_valido = 1;
                            break;
                        
                        case 3: 
                            printf("Você escolheu o Suco.\n");
                            preco_unitario = 8.00f; 
                            produto_valido = 1;
                            break;
                        
                        case 4: 
                            printf("Você escolheu o Salgado.\n");
                            preco_unitario = 7.00f;
                            produto_valido = 1;
                            break;
                        
                        case 5: 
                            printf("Você escolheu o Café.\n");
                            preco_unitario = 4.00f; 
                            produto_valido = 1;
                            break;
                    
                        default:
                            printf("\nERRO Produto não cadastrado! Tente novamente.\n");
                            produto_valido = 0;
                    }
                } while (produto_valido == 0);
                
// Validação da quantidade
                do {
                    printf("Digite a quantidade desejada: ");
                    if (scanf("%d", &quantidade) != 1) {
                        printf("ERRO! Digite um número válido.\n");
                        while (getchar() != '\n');
                        quantidade = -1;
                        continue;
                    }
                    while (getchar() != '\n');

                    if (quantidade <= 0) {
                        printf("ERRO! Quantidade inválida! Deve ser maior que zero (Ex: 1, 2, 3...).\n");
                    }
                } while (quantidade <= 0);

                pedido_total_bruto += (preco_unitario * quantidade);
                pedido_total_itens += quantidade;
              
                printf("Adicionar outro item? 1-Sim / 0-Nao: ");
                scanf("%d", &opcao_continuar);
                while (getchar() != '\n');
                system("clear");
                
            } while (opcao_continuar == 1); 
             
            float pedido_valor_desconto = calcular_desconto(pedido_total_bruto);
            float pedido_total_final = pedido_total_bruto - pedido_valor_desconto;
             
// Resumo do pedido
            printf("\n========================================\n");
            printf("            RESUMO DO PEDIDO            \n");
            printf("========================================\n");
            printf("Cliente: %s", nome);
            printf("Total de itens: %d\n", pedido_total_itens);
            printf("Total Bruto: R$ %.2f\n", pedido_total_bruto);
            printf("Desconto: R$ %.2f\n", pedido_valor_desconto);
            printf("Total Final: R$ %.2f\n", pedido_total_final);
            printf("========================================\n");

// Forma de pagamento
            int forma_pagamento;
            printf("\n----------FORMA DE PAGAMENTO----------\n");
            printf("1 - Dinheiro\n");
            printf("2 - Pix\n");
            printf("3 - Cartão\n");
            printf("Escolha a forma de pagamento: ");
            scanf("%d", &forma_pagamento);
            while (getchar() != '\n');

            if (forma_pagamento == 1) {
                float valor_recebido, troco;
                do {
                    printf("Digite o valor recebido em dinheiro: R$ ");
                    if (scanf("%f", &valor_recebido) != 1) {
                        printf("[ERRO] Valor inválido.\n");
                        while (getchar() != '\n');
                        valor_recebido = 0;
                        continue;
                    }
                    while (getchar() != '\n');

                    if (valor_recebido < pedido_total_final) {
                        printf("ERRO. Valor insuficiente! O total é R$ %.2f. Tente novamente.\n", pedido_total_final);
                    }
                } while (valor_recebido < pedido_total_final);

                troco = valor_recebido - pedido_total_final;
                printf("Troco a devolver: R$ %.2f\n", troco);
            } else if (forma_pagamento == 2) {
                printf("Pagamento via Pix selecionado. Transação aprovada!\n");
            } else if (forma_pagamento == 3) {
                printf("Pagamento via Cartão selecionado. Transação aprovada!\n");
            } else {
                printf("Opção inválida. Considerando como Dinheiro sem troco.\n");
            }

            printf("\nPedido registrado com sucesso!\n");

//Atualização dos acumuladores da sessão
            sessao_total_pedidos++;
            sessao_total_itens += pedido_total_itens;
            sessao_faturamento_bruto += pedido_total_bruto;
            sessao_descontos_totais += pedido_valor_desconto;
            sessao_faturamento_final += pedido_total_final;

            printf("\nPressione ENTER para voltar ao Menu Principal...");
            getchar();
            system("clear");

        } else if (opcao_menu == 2) {
//Chama a Calculadora
            calculadora();

        } else if (opcao_menu == 3) {
//Simular Desconto
            float valor_arbitrario;
            
            printf("\n----SIMULADOR DE DESCONTO----\n");
            printf("Digite um valor de compra para testar: R$ ");
            if (scanf("%f", &valor_arbitrario) != 1) {
                printf("ERRO. Valor inválido\n");
                while (getchar() != '\n');
            } else {
                while (getchar() != '\n');
                float desconto_simulado = calcular_desconto(valor_arbitrario);
                float total_final_simulado = valor_arbitrario - desconto_simulado;

                printf("\n----------------------------------------\n");
                printf("Valor Bruto Informado: R$ %.2f\n", valor_arbitrario);
                printf("Desconto Aplicado:     R$ %.2f\n", desconto_simulado);
                printf("Valor Final com Desconto: R$ %.2f\n", total_final_simulado);
                printf("----------------------------------------\n");
            }

            printf("\nPressione ENTER para voltar ao Menu Principal...");
            getchar();
            system("clear");

        } else if (opcao_menu == 4) {
            
//RELATÓRIO DA SESSÃO
            printf("\n========================================\n");
            printf("          RELATÓRIO DA SESSÃO           \n");
            printf("========================================\n");
            printf("Total de pedidos realizados: %d\n", sessao_total_pedidos);
            printf("Total de itens vendidos:     %d\n", sessao_total_itens);
            printf("Faturamento Bruto Total:     R$ %.2f\n", sessao_faturamento_bruto);
            printf("Descontos Concedidos Totais: R$ %.2f\n", sessao_descontos_totais);
            printf("Faturamento Final (Líquido): R$ %.2f\n", sessao_faturamento_final);
            printf("========================================\n");

            printf("\nPressione ENTER para voltar ao Menu Principal...");
            getchar();
            system("clear");

        } else if (opcao_menu == 0) {
            printf("\nEncerrando o sistema. Até logo!\n");
        } else {
            // Se digitar qualquer número fora do intervalo (ex: 9)
            printf("\nERRO Opção '%d' desconhecida! Escolha uma opção válida do menu.\n", opcao_menu);
        }

    } while (opcao_menu != 0);

    return 0;
}

//CALCULADORA RÁPIDA
void calculadora() {
    int opcao_calculadora;
    float a, b, resultado;

    do {
        printf("\n--- CALCULADORA RAPIDA ---\n");
        printf("1 - Somar\n");
        printf("2 - Subtrair\n");
        printf("3 - Multiplicar\n");
        printf("4 - Dividir\n");
        printf("0 - Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao_calculadora) != 1) {
            printf("ERRO Entrada inválida!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

//Se o usuário escolher 0, volta ao menu principal
        if (opcao_calculadora == 0) {
            printf("Voltando ao menu principal...\n");
            break;
        }

        if (opcao_calculadora >= 1 && opcao_calculadora <= 4) {
            printf("Digite o primeiro número: ");
            scanf("%f", &a);
            while (getchar() != '\n');
            
            printf("Digite o segundo numero: ");
            scanf("%f", &b);
            while (getchar() != '\n');
        }

        switch (opcao_calculadora) {
            case 1:
                resultado = a + b;
                printf("Resultado: %.2f\n", resultado);
                break;

            case 2:
                resultado = a - b;
                printf("Resultado: %.2f\n", resultado);
                break;

            case 3:
                resultado = a * b;
                printf("Resultado: %.2f\n", resultado);
                break;

            case 4:
// Bloqueio de divisão por 0
                if (b == 0) {
                    printf("ERRO Operação bloqueada: Divisão por zero não é permitida!\n");
                } else {
                    resultado = a / b;
                    printf("Resultado: %.2f\n", resultado);
                }
                break;

            default:
                printf("ERRO Opção inválida na calculadora!\n");
        }

    } while (opcao_calculadora != 0);
}
