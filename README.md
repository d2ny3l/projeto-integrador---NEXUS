# projeto integrador - corrida de carrinhos
## Equipe
**Nome:** NEXUS 
**Turma:** Meca3M
**Professor técnico:** Breno Meira Moura de Amorim
### Integrantes e suas funçoes
| Integrante | Área principal | Responsabilidades |
|---|---|---|
| Maria Camily | Piloto e calibração | Testes de dirigibilidade, calibração e operação |
| João Mario | Mecânica | Chassi, direção, transmissão e montagem |
| Pedro Ismael | Projeto e documentação | Arquitetura, desenhos, organização da documentação |
| Flavia Ludmila | Eletrônica e integração elétrica | Alimentação, drivers, motores, sensores e conexões |
| Daniel Medeiros | Software e controle | Comunicação, controle, sensores e automação |

---

## Objetivo do projeto
Desenvolver um veículo terrestre em pequena escala para participação na Competição de Carrinhos do Projeto Integrador. O veículo deverá percorrer a pista definida pela organização, respeitando os requisitos do regulamento e utilizando a interface de controle disponibilizada.

---

## Conceito da solução
- arquitetura de tração: dois motores (um dianteiro e outro traseiro) para controle das rodas;
- direção: servomotor integrado ao conjunto do carrinho;
- controlador principal:Esp32;
- driver de motores: Ponte H;
- câmera embarcada: smartphone convencional acoplado ao veículo;
- estratégia de alimentação: duas baterias de 4,5 V;
- sensores adicionais: não há sensores adicionais definidos;
- recursos de automação: não há recursos de automação; operação voltada ao controle remoto.
---

## Arquitetura geral
ainda será organizada

### Subsistemas
- **Mecânica:** Responsável pela estrutura física do carrinho, chassi, fixação de motores, rodas e alinhamento das peças para garantir estabilidade e mobilidade.
- **Eletrônica:** Responsável pela integração dos componentes de hardware, incluindo o microcontrolador (ESP32), drivers de motor e a fiação que conecta todo o circuito.
- **Software:** Desenvolvimento e implementação do código responsável por controlar os motore e receber os comandos externos para fazer o carrinho se movimentar corretamente.
- **Comunicação:** Gerenciamento da forma como o carrinho recebe comandos
- **Alimentação:**  Sistema responsável por fornecer energia estável e segura para todo o circuito, gerenciando baterias e o fluxo elétrico para motores e eletrônica.

---

## Estado atual do projeto
O progresso foi lento no inicio mas agora estamos com ele 100% pronto.
Concluímos o código final, o desenho técnico e o esquema elétrico.
o carrinho está com todas as suas conexões eletrônicas funcionando.
fizemos testes de pilotagem com o carrinho.

### Concluído
- [x] Definição da arquitetura geral
- [X] Projeto mecânico 
- [X] Diagrama elétrico
- [x] Comunicação com o sistema da organização
- [X] Controle dos motores em bancada
- [X] Integração mecânica
- [X] Integração eletroeletrônica
- [X] Teste do veículo em movimento
- [x] Integração da câmera

### Em produção
- a parte mecânica do carro(adaptando ele para uso)
- desenho mecânico do carro 
- código para o carro
- testes para o funcionamento do carro em movimento
  
### Principais pendencias
- teste do carro com o volante
- testar a integração da câmera

---

## planejamento
O registro das atividades semanais esta disponivel em:
[`PROGRESSO.md`](PROGRESSO.md)

---

## Documentação tecnica
```text
docs/
├── arquitetura/
├── mecanica/
├── eletronica/
├── software/
└── testes/
```
### Documentos disponíveis
- **Arquitetura geral:** 
- **Projeto mecânico:** [`mecanica`](mecanica): https://drive.google.com/file/d/15o8KNV3ds3pSefkErK66M_AK-FJD7zQu/view?usp=drivesdk
- **Diagrama elétrico:** https://u.easyeda.com/join?type=project&key=a5a37572f226f9c19857f67c44e03b58&inviter=37e47553772144d29d3ed184d3266b24
- **Documentação do software:** [`softwares`](softwares)
- **Lista de materiais:** 
- **Registros de testes:**

---

## Materiais e componentes
| Item | Quantidade | Origem | Situação |
|---|---:|---|---|
| ESP32 | 1 | Kit da organização | Disponível |
| Motor DC | 2 | Kit da organização | Disponível |
| Driver de motor | 1 | Kit da organização | Disponível |
| ____________________ | ___ | Equipe / organização | ____________________ |
 
---

## comunicação com a organização
### Comandos
-
-
-
-
### Telemetria
-
-
-

---

## Testes realizados
| Data | Teste | Resultado | Próxima ação |
|---|---|---|---|
| 21/09/2026 |verificamos se os motores, a ponte H e Esp32 do kit estava funcionando |nosso esp estava queimado | substituir o esp32 por outro |
| /2026 |teste com um novo esp32 |funcionando |integrar o esp32 no circuito eletrônico|
| /2026 |integração do código no esp32 para fazer o carro do kit andar |ainda não funcionou |fazer outros testes|
| /2026 |verificamos a corrente nos componentes do chassi para procurar algum erro |esp32 queimado| utilizar um esp32 mini |
| /2026 |testar outro novo esp32 que conseguimos  | funcionando | integrar no circuito |
| /2026 |trocar o uso da fonte por baterias |funcionou| integrar as baterias no circuito |
| 16/10/2026 |teste com o carro junto com um código simples para fazer o carro andar em quatro direções |funcionou|  |


---

## Observações 
- o documento está com algumas pendências mas em breve serão ajustadas.
