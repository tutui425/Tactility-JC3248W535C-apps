# Pocket Battery — Tactility 0.10.0-dev

Aplicativo externo para ESP32-S3 / Guition JC3248W535C.

## Funções
- Procura um dispositivo ativo do tipo `POWER_SUPPLY_TYPE`.
- Lê capacidade (%), tensão (mV) e estado de carregamento quando suportados.
- Atualiza a interface a cada 2 segundos.
- Não acessa GPIO diretamente e não altera firmware, drivers ou Device Tree.

## Limitação conhecida
A API Power Supply existe no código-fonte Tactility 0.10.0-dev, mas o source ZIP analisado não contém um perfil específico `guition-jc3248w535c`. Portanto, ainda é necessário testar no firmware instalado se ele expõe um dispositivo de bateria e as propriedades correspondentes.

## Estado
Protótipo inicial. Ainda não compilado nem validado. O build deve usar o SDK extraído da mesma distribuição/revisão 0.10.0-dev do firmware, nunca presumir compatibilidade com SDK 0.9.0 ou 0.7.0.
