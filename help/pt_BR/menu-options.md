# Opções

O menu **Opções** contém as preferências e a configuração da interface.

- **Preferências…** (`Ctrl+P`) — a caixa de diálogo principal de configurações:
  Geral, Interface, Legendas, Teclado e mouse, Lista de reprodução, Unidades, TV,
  Tipos de arquivo, Atualizações, Rede e Avançado. As mudanças se aplicam na
  hora; **Cancelar** as reverte.
  - **Geral ▸ Vídeo** define o modo **Desentrelaçar** padrão (Nenhum / Yadif
    / Bwdif / Automático) para arquivos recém-abertos — altere por arquivo
    em *Vídeo ▸ Desentrelaçar* (apenas Nenhum/Yadif/Bwdif; o Automático não
    é oferecido ali, já que só faz sentido como padrão). **Automático** usa
    Bwdif, mas somente nos quadros que o próprio arquivo marca como
    entrelaçados, deixando os quadros progressivos inalterados.
  - **Geral ▸ Áudio e legendas preferidas** define os idiomas entre os
    quais o Vivace escolhe automaticamente as faixas incorporadas de um
    arquivo. **Mostrar legendas por padrão** ativa uma automaticamente
    quando disponível; sua subopção **...mas não se o áudio já estiver em
    um idioma preferido** ignora essa legenda automática quando seu idioma
    corresponder à faixa de áudio realmente selecionada — útil se você já
    entende o áudio e não quer uma legenda no mesmo idioma distraindo.
    Quando um arquivo tem uma faixa de legendas bitmap e uma faixa de
    legendas de texto no mesmo idioma, por exemplo um MP4 criado a
    partir de uma gravação de TV, o Vivace escolhe a faixa bitmap. A
    faixa bitmap mantém a posição e a cor das legendas.
  - **Rede** tem as abas OpenSubtitles, YouTube, Proxy e Transmissão; **Proxy**
    configura um proxy HTTP ou SOCKS5 opcional, aplicado a todo o aplicativo
    (busca no OpenSubtitles, verificação de atualizações e, somente com HTTP,
    reprodução e yt-dlp); **Transmissão** fixa a porta em que *Reproduzir ▸
    Enviar para ▸ Smartphone/tablet* escuta. A senha da conta do OpenSubtitles
    e a senha do proxy agora são armazenadas com segurança no gerenciador de
    credenciais do sistema operacional, e não nas próprias configurações do
    Vivace.
- **Mostrar ícone na bandeja do sistema** — manter o Vivace acessível pela bandeja.
- **Barras de ferramentas**
  - **Barra de ferramentas** / **Barra de controle** — mostrar ou ocultar cada barra.
  - **Editar barra de ferramentas principal…** / **Editar barra de controle…** —
    escolher quais botões aparecem, sua ordem e o tamanho dos ícones.
- **Barra de status**
  - **Mostrar barra de status** e o que ela exibe: **Info de vídeo**, **Info de
    áudio**, **Info de formato**, **Info de taxa de bits**, **Contador de
    quadros**, **Mostrar tempo total**, **Mostrar tempo restante** e **Mostrar a
    hora atual com milissegundos**.

**Dica:** o layout geral (Basic / Mini / MPC) se escolhe em *Preferências ▸ Interface*.

## Instalando e atualizando o yt-dlp

*Preferências ▸ Rede ▸ YouTube* tem uma caixa de seleção **Usar yt-dlp
gerenciado** que controla como o Vivace obtém e mantém o programa `yt-dlp`
que ele usa para reproduzir links do YouTube:

- **Ativada** (o padrão) — o Vivace pode instalar o `yt-dlp` para você e
  mantê-lo atualizado. O campo **Caminho do yt-dlp:** fica fixo na própria
  cópia do Vivace e não pode ser editado diretamente; use o botão
  **Instalar / atualizar o yt-dlp…** (ao lado da caixa de seleção) sempre
  que quiser buscar a versão oficial mais recente. A configuração
  **Atualizar o yt-dlp automaticamente:** também fica disponível, permitindo
  que o Vivace execute essa atualização por conta própria — **Nunca**, ou
  então **Toda vez que o yt-dlp for executado**, ou uma vez por
  **dia**/**semana**. Uma atualização automática é executada pouco antes de
  uma URL do YouTube ser de fato resolvida ou baixada, então a primeira
  reprodução depois que ela vence demora um pouco mais; se a própria
  atualização falhar (por exemplo, sem rede), o Vivace segue discretamente
  com a versão já instalada em vez de bloquear a reprodução.
- **Desativada** — para um yt-dlp que você mesmo gerencia (por exemplo,
  instalado via `pip` ou o gerenciador de pacotes do seu sistema
  operacional). O campo **Caminho do yt-dlp:** se torna editável, para que
  você possa apontá-lo para essa cópia, e **Atualizar o yt-dlp
  automaticamente** fica desativado — o Vivace nunca instala nem atualiza um
  yt-dlp que não gerencia. O botão **Instalar / atualizar o yt-dlp…** também
  fica desativado nesse modo.

## Instalando o provedor de token PO do YouTube

Vídeos recentes do YouTube exigem cada vez mais um **token PO
(proof-of-origin)** só para conseguir reproduzir — um requisito geral de
reprodutibilidade, independente de cookies ou de estar conectado. Sem ele,
o yt-dlp informa que o vídeo está indisponível mesmo para uma solicitação
comum e anônima. Isso se aplica a **ambos** os modos, Transmissão e Baixar
e reproduzir, ao contrário dos cookies (somente para download, veja abaixo)
ou do Deno (uma preocupação principalmente do Baixar e reproduzir, veja
mais adiante).

*Preferências ▸ Rede ▸ YouTube* tem um botão **Instalar o provedor de
token PO…** que configura o projeto da comunidade **"BgUtils POT
Provider"**: um pequeno plugin do yt-dlp mais um script — executado sob
demanda via Deno, o mesmo programa abordado mais adiante — que permite ao
yt-dlp gerar um token automaticamente. Clique nele, aguarde o breve
processo de download e compilação terminar, e pronto; o texto do botão
muda para **Reinstalar / atualizar o provedor de token PO…** depois de
instalado, para caso uma atualização seja necessária mais tarde.

**Vale lembrar:**

- Isso exige uma instalação funcional do Deno (veja "Instalando o Deno para
  downloads do YouTube" abaixo) — o botão baixa e compila o próprio script
  do provedor, que o yt-dlp então executa via Deno sempre que um vídeo
  realmente precisa de um token.
- Nem todo vídeo precisa de um token PO, então a reprodução pode funcionar
  bem sem essa instalação — mas se um vídeo se informa como indisponível
  quando reproduz normalmente em outro lugar, vale a pena instalar.
- **No Android,** isso já vem incluído no Vivace e é configurado
  automaticamente — não há nada para instalar nem um botão equivalente; ele
  simplesmente funciona.

## Cookies para downloads do YouTube

Os modos do YouTube **Baixar e reproduzir** e **Ferramenta externa** podem
agir como se você estivesse conectado — necessário para vídeos com
restrição de idade, exclusivos para membros ou vinculados de outra forma a
uma conta, e é isso que também libera downloads em HD/4K completo. O
Vivace tem suporte a três formas de fornecer cookies (todas em
*Preferências ▸ Rede ▸ YouTube*): **Obter cookies do navegador** no
Windows/Linux/macOS, **Fazer login no YouTube…** no Android, e exportar
manualmente um arquivo `cookies.txt` como alternativa em qualquer
plataforma.

### Obter cookies do navegador (recomendado no Windows/Linux/macOS)

A caixa de seleção **Obter cookies do navegador:** lista Firefox, Chrome,
Edge, Brave, Chromium, Opera, Safari, Vivaldi e Whale. Escolha seu
navegador e o Vivace lê os cookies dele ao vivo, todas as vezes — nada para
exportar, nada que fique desatualizado.

**Vale lembrar:**

- O YouTube reduziu bastante a vida útil dos próprios cookies, então um
  arquivo `cookies.txt` exportado anteriormente (veja abaixo) pode ficar
  desatualizado em poucos dias — essa opção evita isso por completo,
  lendo o próprio armazenamento de cookies do navegador, sempre atualizado.
- **No Windows, só o Firefox realmente funciona aqui.** Chrome, Edge e
  outros navegadores baseados em Chromium no Windows criptografam os
  cookies de um jeito vinculado ao próprio binário do navegador
  ("App-Bound Encryption", Chrome 127+) — isso impede totalmente que o
  yt-dlp, e qualquer outra ferramenta externa, os leia. É uma restrição do
  lado do Chrome; os próprios desenvolvedores do yt-dlp não conseguem
  contorná-la. Linux e macOS com Chrome/Edge não são afetados por isso e
  funcionam normalmente.
- Selecionar um navegador aqui tem prioridade sobre o campo **Arquivo de
  cookies:** abaixo, quando os dois estiverem definidos.
- **Não funciona no Android de jeito nenhum, e também não funciona no
  Chrome/Edge no Windows** — veja **Fazer login no YouTube** abaixo para
  os dois casos.

### Fazer login no YouTube (Android, e uma alternativa para Chrome/Edge no Windows)

*Preferências ▸ Rede ▸ YouTube* tem um botão **Fazer login no YouTube…**
(ao lado do campo do arquivo de cookies) que abre uma página de login de
verdade dentro do próprio Vivace — usando uma WebView incorporada e nativa
do sistema operacional no Android, ou uma visualização baseada em Chromium
que acompanha o Vivace (QtWebEngine) no Windows/Linux/macOS. Faça login
com a conta cujo acesso você quer usar e depois toque em **Salvar
cookies** — o Vivace lê os cookies de sessão resultantes e os salva
automaticamente como o arquivo de cookies ativo. Toque em **Fechar**
quando terminar. No Android, essa é a única forma de obter cookies
atualizados; no desktop, ela serve principalmente como alternativa para
Chrome/Edge no Windows, onde **Obter cookies do navegador** acima não
consegue ler os cookies deles — de qualquer forma, não há nada para
exportar nem para transferir manualmente de outro dispositivo.

**Vale lembrar:**

- O Android não tem nenhum equivalente a um armazenamento de cookies de
  navegador de mesa que possa ser lido ao vivo (o armazenamento de cada
  app é isolado do de todos os outros) — por isso isso funciona de um
  jeito diferente da opção de desktop: fazer login *dentro* do navegador
  incorporado do próprio Vivace é o substituto prático.
- No desktop, essa é uma sessão de navegador real e separada, controlada
  pelo próprio Vivace — um recurso bem mais pesado do que **Obter cookies
  do navegador** (ele traz seu próprio motor de navegador), então vale a
  pena usá-lo principalmente onde essa opção mais simples não funciona,
  ou seja, Chrome/Edge no Windows.
- O YouTube troca de tempos em tempos os cookies de login de cada página
  do YouTube aberta. Depois de cada troca, os cookies salvos param de
  funcionar. Por isso, **Salvar cookies** abre primeiro uma página do
  YouTube que não executa scripts e só então salva os cookies. **Fechar**
  também fecha a página do YouTube.
- Cada **Fazer login no YouTube…** inicia uma nova sessão, então é preciso
  fazer login novamente todas as vezes. O arquivo de cookies do último
  **Salvar cookies** continua funcionando até que novos cookies sejam
  salvos.

### Exportando cookies para um arquivo (alternativa em qualquer plataforma)

O campo **Arquivo de cookies:** espera um arquivo de texto simples
`cookies.txt` no formato clássico de cookies do Netscape (o mesmo formato
que a própria opção `--cookies` do yt-dlp lê) — use isso quando nenhuma
das duas opções ao vivo acima estiver disponível ou funcionar para você
(por exemplo, se **Fazer login no YouTube** não estiver disponível na sua
versão do Vivace).

**Para criar um:**

1. Faça login em youtube.com no seu navegador do dia a dia, usando a conta
   cujo acesso você quer usar.
2. Instale uma extensão de navegador para exportar cookies que grave no
   formato Netscape — no Chrome, Edge ou Brave, procure na loja de
   extensões do seu navegador por algo como "Get cookies.txt"; no Firefox,
   procure por "cookies.txt". Qualquer extensão que declare claramente
   exportar no formato clássico Netscape `cookies.txt` vai funcionar.
3. Com youtube.com aberto em uma aba, use a extensão para exportar os
   cookies desse site e salve o resultado em algum lugar do disco como um
   arquivo `.txt`.
4. No Vivace, abra *Preferências ▸ Rede ▸ YouTube* e use **Procurar…** ao
   lado de **Arquivo de cookies:** para selecionar esse arquivo.

**No Android:** prefira **Fazer login no YouTube…** acima — não é preciso
nenhum passo de exportação/transferência. Se ainda assim você quiser fazer
dessa forma, o Chrome para Android não é compatível com extensões de
navegador, então os passos 2–3 acima não podem ser feitos no próprio
dispositivo. Exporte o `cookies.txt` em um computador de mesa ou notebook
como descrito acima, depois transfira esse arquivo para seu dispositivo
Android (por exemplo, via armazenamento em nuvem, um cabo USB ou e-mail)
antes de usar **Procurar…** no passo 4.

**Vale lembrar:**

- Um arquivo `cookies.txt` é, na prática, uma sessão de login salva —
  qualquer pessoa que tenha o arquivo pode agir como sua conta do YouTube
  até os cookies expirarem ou você sair da conta. Guarde-o em um lugar
  privado e não o compartilhe.
- Os cookies expiram. Se downloads que antes funcionavam começarem a
  falhar, ou caírem para um resultado público/de qualidade inferior,
  exporte um novo `cookies.txt` — ou mude para **Obter cookies do
  navegador** acima, se disponível, para evitar isso por completo.

**Aplica-se aos dois métodos acima:**

- Os cookies são usados apenas pelo caminho de **download** (Baixar e
  reproduzir / Ferramenta externa). O Vivace propositalmente nunca envia
  cookies no modo de **streaming** — uma URL de streaming autenticada fica
  vinculada a essa sessão de um jeito que o reprodutor de vídeo simples do
  Vivace não consegue abrir, então o streaming permanece anônimo não
  importa como os cookies estejam configurados.

## Instalando o ffmpeg para downloads do YouTube

O modo **Baixar e reproduzir** precisa do `ffmpeg` para combinar os fluxos
separados de vídeo e áudio que o yt-dlp baixa em um único arquivo
reproduzível — o YouTube raramente oferece HD como um único fluxo
combinado, então uma faixa de vídeo e uma faixa de áudio são baixadas
separadamente e depois combinadas. O campo **Local do ffmpeg:**
(*Preferências ▸ Rede ▸ YouTube ▸ Baixar e reproduzir*) informa ao yt-dlp
onde encontrá-lo; deixe-o em branco para usar o `ffmpeg` do PATH do seu
sistema.

**Para instalar o ffmpeg:**

1. **Windows** — a opção mais fácil é um gerenciador de pacotes:
   `winget install ffmpeg` (ou `scoop install ffmpeg` / `choco install
   ffmpeg`). Como alternativa, baixe um pacote pré-compilado em
   [gyan.dev](https://www.gyan.dev/ffmpeg/builds/) ou
   [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds) e
   descompacte-o em algum lugar.
2. **macOS** — `brew install ffmpeg` (Homebrew).
3. **Linux** — instale-o pelo gerenciador de pacotes da sua distribuição,
   por exemplo `sudo apt install ffmpeg` (Debian/Ubuntu), `sudo dnf
   install ffmpeg` (Fedora), ou `sudo pacman -S ffmpeg` (Arch).
4. Se você adicionou o ffmpeg ao PATH do sistema, deixe **Local do
   ffmpeg:** em branco. Caso contrário, cole nesse campo o caminho da
   *pasta* que contém o executável `ffmpeg` (não o executável em si).
5. Reinicie o Vivace (ou apenas tente o download de novo) depois de
   instalar.

**Vale lembrar:**

- Essa é uma dependência do **yt-dlp**, assim como o Deno logo abaixo — o
  Vivace apenas o executa como um processo externo.
- O modo **Transmissão** nunca precisa do ffmpeg, já que reproduz um único
  fluxo já combinado; só o **Baixar e reproduzir** precisa, porque esse
  modo busca vídeo e áudio separadamente e os combina localmente.
- Se um download falhar com um erro relacionado à combinação, verifique
  primeiro o local do ffmpeg — essa é a causa mais comum, além de um Deno
  ausente ou desatualizado.

## Instalando o Deno para downloads do YouTube

O próprio yt-dlp — não apenas o Vivace — usa um ambiente de execução
JavaScript externo separado para resolver os desafios que o YouTube impõe
antes de fornecer a URL de download real de um vídeo. Segundo a própria
documentação do yt-dlp, funcionar sem um deles é "descontinuado"
(deprecated), mas não falha diretamente: a disponibilidade de formatos
simplesmente é reduzida, e **de forma severa para uma solicitação com login
(cookies)** — exatamente o tipo de solicitação que o modo **Baixar e
reproduzir** faz para desbloquear vídeos em HD, exclusivos para membros e
com restrição de idade. O modo **Transmissão** nunca envia cookies (veja
"Cookies para downloads do YouTube" acima), então não é o caso
mais grave e funciona bem sem o Deno na maioria dos casos. É por isso que o
campo **Caminho do Deno:** fica em *Preferências ▸ Rede ▸ YouTube ▸ Baixar
e reproduzir*, e não como uma configuração geral do YouTube. O yt-dlp
oferece suporte a vários ambientes de execução JavaScript; o Deno é o que
ele procura por padrão.

**Para instalar o Deno:**

1. Siga as instruções de instalação oficiais em
   [docs.deno.com](https://docs.deno.com/runtime/getting_started/installation/)
   para o seu sistema operacional (um script de instalação, ou um
   gerenciador de pacotes como winget/scoop/Homebrew/apt, dependendo da
   plataforma).
2. Certifique-se de que o executável `deno` acabe no PATH do seu sistema —
   os instaladores acima normalmente fazem isso para você. No Windows,
   certifique-se de obter o `deno`, e não o `denort` (um executável
   diferente e relacionado que não funciona aqui).
3. Se preferir não modificar o PATH, deixe-o como está e, em vez disso,
   cole o caminho completo em **Caminho do Deno:** (*Preferências ▸ Rede ▸
   YouTube ▸ Baixar e reproduzir*).
4. Reinicie o Vivace (ou apenas tente o download novamente) depois de
   instalar.

**Vale lembrar:**

- Isso é uma dependência do **yt-dlp**, não do Vivace diretamente — o
  Vivace apenas executa o yt-dlp como um processo externo e nunca invoca o
  Deno por conta própria.
- O yt-dlp exige uma versão do Deno razoavelmente recente (2.3.0 ou
  posterior no momento em que isso foi escrito). Se os downloads
  continuarem mostrando qualidade reduzida ou erros de formato depois da
  instalação, verifique `deno --version` e atualize-o se estiver
  desatualizado.
- Essa exigência vem de mudanças do lado do YouTube/yt-dlp, não do Vivace
  — o mesmo campo **Caminho do Deno:** existe exatamente por esse motivo e
  não precisa de nenhuma configuração adicional depois que o próprio Deno
  estiver instalado e acessível.

## Suavização de legendas em bitmap

*Preferências ▸ Legendas ▸ Legendas em bitmap* tem uma configuração
**Suavização:** (0–3, padrão 1) para legendas exibidas como imagens em
vez de texto: faixas de subimagem de DVD, PGS e DVB. Isso abrange tanto
as legendas próprias de um disco DVD real quanto uma faixa de legenda
incorporada do mesmo tipo em um arquivo de vídeo comum (por exemplo, um
arquivo .mp4 com uma faixa no codec `dvd_subtitle`). Esses formatos são
imagens bitmap pré-renderizadas, gravadas na resolução nativa em
definição padrão (SD) quando a fonte foi criada — suas bordas podem
parecer serrilhadas ao serem ampliadas para o tamanho de uma janela
moderna. O Vivace pode aplicar um leve desfoque para suavizar essas
bordas:

- **0** — desativado; mostra o bitmap de legenda original exatamente
  como foi criado.
- **1** (padrão) — suaviza as bordas mais ásperas mantendo o texto com
  um brilho praticamente total.
- **2** / **3** — desfoque progressivamente maior.

Essa configuração afeta apenas as legendas em bitmap — não tem nenhum
efeito sobre o renderizador de legendas externo próprio do Vivace
(SRT/VTT/ASS) nem sobre faixas de legenda de texto comuns, que usam
caminhos de renderização diferentes.
