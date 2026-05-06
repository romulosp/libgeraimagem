#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "GeradorImagem.h"
#include "qrencode.h"
#include <iostream>
#include <cstdio>

std::string GeradorImagem::gerarImagemRGB(
    const std::string& nomeArquivo,
    int largura,
    int altura,
    const std::vector<unsigned char>& dadosRGB
) {
    int resultado = stbi_write_png(
        nomeArquivo.c_str(),
        largura,
        altura,
        3,
        dadosRGB.data(),
        largura * 3
    );

    if (resultado == 0) {
        std::cerr << "Erro ao gerar imagem\n";
        return "";
    }

    return nomeArquivo;
}

std::vector<unsigned char> GeradorImagem::gerarQRCodeData(
    const std::string& texto,
    int tamanho
) {
    QRcode* qr = QRcode_encodeString(
        texto.c_str(),
        0,
        QR_ECLEVEL_L,
        QR_MODE_8,
        1
    );

    if (!qr) {
        std::cerr << "Erro ao gerar QR Code: falha na codificacao" << std::endl;
        return {};
    }

    int qrSize = qr->width;
    int scale = tamanho / qrSize;
    if (scale < 1) scale = 1;

    int imgSize = qrSize * scale;

    std::vector<unsigned char> imagem(imgSize * imgSize * 3);

    for (int y = 0; y < qrSize; y++) {
        for (int x = 0; x < qrSize; x++) {
            int pixel = qr->data[y * qrSize + x] & 1;
            unsigned char cor = pixel ? 0 : 255;  // Preto = 0, Branco = 255

            for (int dy = 0; dy < scale; dy++) {
                for (int dx = 0; dx < scale; dx++) {
                    int px = ((y * scale) + dy) * imgSize + ((x * scale) + dx);
                    imagem[px * 3 + 0] = cor;  // R
                    imagem[px * 3 + 1] = cor;  // G
                    imagem[px * 3 + 2] = cor;  // B
                }
            }
        }
    }

    QRcode_free(qr);

    // Converte para PNG usando stb_image_write
    unsigned char* png_data = nullptr;
    int png_size = 0;

    png_data = stbi_write_png_to_mem(imagem.data(), 0, imgSize, imgSize, 3, &png_size);

    std::vector<unsigned char> resultado;
    if (png_data && png_size > 0) {
        resultado.assign(png_data, png_data + png_size);
        free(png_data);
    }

    return resultado;
}

std::string GeradorImagem::gerarQRCode(
    const std::string& texto,
    const std::string& nomeArquivo,
    int tamanho
) {
    std::vector<unsigned char> dados = gerarQRCodeData(texto, tamanho);

    if (dados.empty()) {
        std::cerr << "Falha ao gerar QR Code data" << std::endl;
        return "";
    }

    FILE* arquivo = fopen(nomeArquivo.c_str(), "wb");
    if (!arquivo) {
        std::cerr << "Falha ao criar arquivo: " << nomeArquivo << std::endl;
        return "";
    }

    fwrite(dados.data(), 1, dados.size(), arquivo);
    fclose(arquivo);

    std::cout << "QR Code salvo em: " << nomeArquivo << std::endl;
    return nomeArquivo;
}

std::string GeradorImagem::gerarImagemCorSolida(
    const std::string& nomeArquivo,
    int largura,
    int altura,
    unsigned char r,
    unsigned char g,
    unsigned char b
) {
    std::vector<unsigned char> dados(largura * altura * 3);

    for (int i = 0; i < largura * altura; i++) {
        dados[i * 3 + 0] = r;
        dados[i * 3 + 1] = g;
        dados[i * 3 + 2] = b;
    }

    return gerarImagemRGB(nomeArquivo, largura, altura, dados);
}
