#ifndef GERADORIMAGEM_H
#define GERADORIMAGEM_H

#include <string>
#include <vector>

class GeradorImagem {
public:
    // Gera QR Code e salva em arquivo
    static std::string gerarQRCode(const std::string& texto,
                                   const std::string& nomeArquivo,
                                   int tamanho = 200);

    // Gera QR Code e retorna os dados em memória (para usar diretamente no pinpad)
    static std::vector<unsigned char> gerarQRCodeData(const std::string& texto, int tamanho = 200);

    // Gera imagem RGB e salva em arquivo
    static std::string gerarImagemRGB(const std::string& nomeArquivo,
                                      int largura,
                                      int altura,
                                      const std::vector<unsigned char>& dadosRGB);

    // Gera imagem cor sólida
    static std::string gerarImagemCorSolida(const std::string& nomeArquivo,
                                            int largura,
                                            int altura,
                                            unsigned char r,
                                            unsigned char g,
                                            unsigned char b);
};

#endif // GERADORIMAGEM_H
