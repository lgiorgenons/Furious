# HVR + hyper-reV — Relatório do Projeto

## Repositórios

| Repo | Remote | Branch |
|------|--------|--------|
| **Furious** (cheat HVR) | `https://github.com/lgiorgenons/Furious` | `main` |
| **hv-core** (fork hyper-reV) | `https://github.com/lgiorgenons/hv-core` | `main` |

---

## Como Buildar

### Pré-requisitos
- Windows 10/11
- Visual Studio 2022 com workload "Desktop development with C++"
- Git instalado
- PowerShell 5.1+

### Build do hyper-reV (hypervisor)

```powershell
cd "C:\Users\lucas\Downloads\HVR_[unknowncheats.me]_\hyper-reV"

# se os submodules estiverem vazios (pasta edk2 e openssl sem arquivos):
cd vendor\visual-uefi
git clone --depth 1 https://github.com/nickhall/edk2.git edk2
git clone --depth 1 https://github.com/openssl/openssl.git openssl
cd ..\..

# buildar (PowerShell):
.\build-hv.ps1
```

**Saída:**
- `x64\Release\hyperv-attachment.dll` — o módulo que roda dentro do hypervisor
- `x64\Release\uefi-boot.efi` — bootloader UEFI que carrega tudo

### Build do Furious (cheat)

```powershell
cd "C:\Users\lucas\Downloads\HVR_[unknowncheats.me]_\HVR"

# abrir no Visual Studio:
start HVR.sln

# ou pela linha de comando (precisa do MSBuild no PATH):
msbuild HVR.sln /p:Configuration=Release /p:Platform=x64
```

**Saída:**
- `x64\Release\sw3yx-cheat.exe` — o cheat em si
- `x64\Release\sw3yx-launcher.exe` — launcher que verifica o HV e lança o cheat

---

## Como Instalar o Hypervisor (primeira vez)

**AVISO: Isso modifica o boot do Windows. Tenha um USB de recuperação pronto.**

### Passo 1 — Desativar Secure Boot
1. Reinicia o PC e entra na BIOS (geralmente F2, DEL ou F12 durante o boot)
2. Encontra a opção "Secure Boot" e desativa
3. Salva e sai da BIOS

### Passo 2 — Habilitar Virtualização
1. Na BIOS, procura "Intel VT-x" ou "Intel Virtualization Technology"
2. Ativa se não estiver ativo
3. Salva e sai

### Passo 3 — Copiar arquivos para a partição EFI
1. Abre um CMD como administrador:
```cmd
mountvol S: /s
```
2. Isso monta a partição EFI em S:

3. Copia os arquivos:
```cmd
:: backup do bootmgfw original
copy S:\efi\microsoft\boot\bootmgfw.efi S:\efi\microsoft\boot\bootmgfw.original.efi

:: copia o uefi-boot como o novo bootmgfw
copy /Y x64\Release\uefi-boot.efi S:\efi\microsoft\boot\bootmgfw.efi

:: copia o hyperv-attachment
copy x64\Release\hyperv-attachment.dll S:\efi\microsoft\boot\hyperv-attachment.dll
```

4. Desmonta:
```cmd
mountvol S: /d
```

### Passo 4 — Reiniciar
1. Reinicia o PC normalmente
2. O uefi-boot.efi vai:
   - Carregar o hyperv-attachment.dll pra memória do HV
   - Deletar o hyperv-attachment.dll do disco (auto-limpeza)
   - Restaurar o bootmgfw.original.efi de volta pro bootmgfw.efi
   - Continuar o boot normal do Windows
3. O hypervisor agora está ativo em ring -1

### Passo 5 — Verificar
1. Roda o `sw3yx-launcher.exe`
2. Deve mostrar "online (0x1337)" se o HV estiver funcionando
3. Se mostrar offline, o HV não carregou — verifica os passos acima

---

## Como Usar (cada vez que ligar o PC)

### Se o hypervisor já estiver instalado:
O HV carrega automaticamente no boot. Não precisa reinstalar.

**MAS** — o uefi-boot restaura o bootmgfw original após cada boot. Então pra próxima vez que reiniciar, precisa copiar os arquivos de novo (Passo 3 acima).

### Pra jogar:
1. Abre o `sw3yx-launcher.exe` como administrador
2. Verifica que o HV está online
3. O launcher abre o cheat automaticamente
4. Abre o ROB RUN no Steam
5. O cheat lê a memória do jogo via hypercalls (sem driver, sem inject)

---

## Recuperação (se algo der errado no boot)

### Windows não inicia:
1. Boota pelo USB de instalação do Windows
2. Vai em "Reparar o computador" > "Prompt de Comando"
3. Executa:
```cmd
mountvol S: /s
copy S:\efi\microsoft\boot\bootmgfw.original.efi S:\efi\microsoft\boot\bootmgfw.efi /Y
```
4. Reinicia normalmente

### Alternativa — restaurar pela BIOS:
Algumas BIOS permitem selecionar qual .efi bootar. Seleciona o `bootmgfw.original.efi` direto.

---

## Trabalho Concluído

### 1. HWID Spoof (mergeado)
- Scan de tabelas SMBIOS na memória física
- Shadow pages via SLAT hooks sobre tabelas SMBIOS
- Patch nos Type 1 (System), Type 2 (Baseboard), Type 3 (Chassis)
- Serial, UUID, fabricante e produto aleatórios a cada boot
- Spoof da brand string do CPUID
- Geração aleatória de serial de disco e MAC

### 2. Hypercall Key Dinâmica (mergeado)
- Key muda a cada boot (antes era fixa)
- 48 bits gerada via rdtsc xorshift na init do HV
- Descoberta via CPUID leaf especial — se autodestrói após primeira leitura
- Seguro pra multi-vCPU (atômico)
- Cheat e launcher descobrem a key antes do primeiro hypercall

### 3. Remoção de Strings (mergeado)
- Todas as strings identificáveis nos binários estão XOR-encoded
- Paths de filesystem, nomes de módulos, strings de spoof
- Logs desativados por padrão (precisa de flag pra ativar)
- Nenhuma string em texto plano que identifique o hypervisor

### 4. Compensação TSC Adaptativa (mergeado)
- Anti-cheats medem o overhead de VM-exit via rdtsc
- EMA suaviza o custo por exit (sem jitter)
- Cap de 5000 ciclos por exit (sem spikes)
- Limite de drift total de 50M ciclos (sem divergência de timers)
- Estado por core (sem race condition)

### 5. Build System Corrigido
- PowerShell com `[` no path — corrigido
- Submodules faltando — corrigido
- Referências erradas no vcxproj — corrigido
- Ambos projetos compilam

### 6. Offsets + SDK Atualizados
- Offsets pro build 27672270 (2026-12-25)
- SDK completo com 5832 linhas

### 7. Secure Boot Spoof (implementado)
- Shadow page via SLAT hook na KUSER_SHARED_DATA do Windows
- Patch no byte `DbgSecureBoot` (offset 0x0264) → 1 (ativo)
- Patch no bit `DbgSecureBootEnabled` em `SharedDataFlags` (offset 0x02EC)
- Hook lazy — ativado no primeiro hypercall `test` (quando cheat conecta)
- Atômico — uma vez hookado não repete
- Windows e jogos acham que Secure Boot está ativo mesmo com ele desativado na BIOS
- Necessário pro servidor veterano do ROB RUN que exige Secure Boot

---

## Visão Geral da Arquitetura

```
[Boot UEFI]
  uefi-boot.efi
    -> hookeia load do bootmgfw.efi
    -> hookeia load do winload.efi
    -> hookeia load do hvloader.dll
    -> carrega hyperv-attachment.dll na memória do HV
    -> deleta hyperv-attachment.dll do disco

[Camada do Hypervisor — Ring -1]
  hyperv-attachment.dll
    -> intercepta VM-exits de CPUID
    -> processa hypercalls (leitura/escrita de memória do guest)
    -> HWID spoof via shadow pages SMBIOS + brand CPUID
    -> Secure Boot spoof via shadow page KUSER_SHARED_DATA
    -> compensação TSC adaptativa per-vCPU
    -> key dinâmica com leaf de descoberta single-read

[User Mode — Ring 3]
  sw3yx-launcher.exe
    -> descobre key do HV via CPUID
    -> verifica se HV está online
    -> lança o cheat

  sw3yx-cheat.exe
    -> descobre key do HV via CPUID
    -> lê memória do jogo via hypercalls (sem driver kernel)
    -> ESP, aimbot, lógica do jogo via GameSDK
```

---

## Próximos Passos

### Alta Prioridade

#### 1. Testar no alvo
- Buildar ambos os projetos em Release
- Instalar o HV seguindo o guia acima
- Rodar contra ROB RUN com EAC ativo
- Verificar: HV carrega? Launcher detecta? Cheat lê memória? EAC bane?
- Se banir, anotar em quanto tempo e o que o ban reportou

#### 2. Interceptação de MSR
- **O que é:** o EAC pode executar `rdmsr` no kernel pra ler MSRs como IA32_VMX_BASIC (0x480), IA32_VMX_PINBASED_CTLS (0x481), IA32_FEATURE_CONTROL (0x3A). Se esses retornarem valores que indicam VMX ativo, o anti-cheat sabe que tem um hypervisor.
- **O que fazer:** interceptar VM-exits de rdmsr e retornar valores "limpos" que pareçam uma CPU sem VMX ativo.
- **Onde:** `vmexit.cpp` — adicionar case pra `exit_reason::msr_read`
- **MSRs alvo:**
  - `0x3A` (IA32_FEATURE_CONTROL) — zerar bit de VMX enabled
  - `0x480-0x491` (IA32_VMX_*) — retornar zero ou valores default
  - `0x10` (IA32_TSC) — retornar TSC compensado
- **Risco:** médio. se errar um valor de MSR pode causar BSOD.
- **Complexidade:** média. ~100 linhas de código.

#### 3. Consistência de Timers HPET/APIC
- **O que é:** mesmo com TSC compensado, o anti-cheat pode ler o HPET (High Precision Event Timer) ou APIC timer e comparar com o TSC. Se TSC diz 1000 ciclos mas HPET diz 5000, tem VM-exit escondido.
- **O que fazer:** interceptar leituras MMIO (Memory-Mapped I/O) nos registradores do HPET. O HPET fica mapeado em memória física (geralmente 0xFED00000). Precisa criar uma shadow page via SLAT hook sobre a página do HPET e retornar valores consistentes com o TSC compensado.
- **Onde:** novo arquivo `timer_spoof.hpp/cpp` + hook SLAT na página do HPET
- **Risco:** alto. HPET é usado pelo Windows pra timekeeping. se o spoof for errado, o clock do sistema fica maluco.
- **Complexidade:** alta. ~200-300 linhas. precisa mapear o HPET, calcular o delta, interceptar reads.

### Média Prioridade

#### 4. Trap de rdtsc/rdtscp
- **O que é:** em vez de só ajustar o TSC_OFFSET (que o guest vê na próxima rdtsc), interceptar a instrução rdtsc diretamente. Assim controlamos exatamente o valor que cada rdtsc retorna.
- **O que fazer:** setar o bit "RDTSC exiting" no VMCS (bit 12 do Primary Processor-Based VM-Execution Controls). Cada rdtsc causa um VM-exit e nós retornamos o valor que quisermos.
- **Trade-off:** muito mais VM-exits (rdtsc é chamado milhares de vezes por segundo). Performance cai. Só vale se o TSC_OFFSET sozinho não for suficiente.
- **Complexidade:** média. ~80 linhas.

#### 5. Leituras batch por página
- **O que é:** cada hypercall de leitura causa um VM-exit (~1000-5000 ciclos). O cheat faz dezenas de leituras por frame. Se várias leituras são na mesma página 4KB, podemos ler a página inteira de uma vez e extrair os dados.
- **O que fazer:** no lado do cheat, agrupar os endereços por página (endereço & ~0xFFF). Enviar um hypercall "read_page" que retorna 4096 bytes. Extrair cada offset localmente.
- **Onde:** `hypercall.hpp` (lado cheat) + `hypercall.cpp` (lado HV)
- **Ganho estimado:** se o cheat faz 50 reads por frame e 30 são na mesma página, reduz de 50 VM-exits pra 21. ~40% menos overhead.
- **Complexidade:** média. ~150 linhas em cada lado.

#### 6. CR3 target list
- **O que é:** o hypervisor processa CPUID exits de TODOS os processos. 99% são irrelevantes (explorer, svchost, etc). Podemos filtrar pelo CR3 (page table base) do processo do jogo.
- **O que fazer:** quando o cheat se conecta, ele informa o CR3 do processo alvo via hypercall. O HV só processa CPUID exits desse CR3. Os outros passam direto sem overhead.
- **Ganho:** menos latência no sistema inteiro. o HV fica "invisível" pra processos que não são o jogo.
- **Complexidade:** baixa. ~50 linhas.

### Baixa Prioridade

#### 7. Payload de hypercall encriptado
- **O que é:** os argumentos do hypercall (endereço pra ler, tamanho, etc) passam em registradores da CPU em texto plano. Um driver de anti-cheat com acesso kernel poderia interceptar os CPUID e ver os args.
- **O que fazer:** XOR simples ou ChaCha20 nos args. O HV decripta antes de processar. A key de encriptação é a mesma hypercall key dinâmica.
- **Complexidade:** baixa. ~40 linhas.

#### 8. Anti-debug no cheat
- **O que é:** o EAC pode tentar attachar um debugger no processo do cheat.
- **O que fazer:** NtSetInformationThread(ThreadHideFromDebugger), checar PEB.BeingDebugged, timing checks com QueryPerformanceCounter.
- **Complexidade:** baixa. ~60 linhas.

#### 9. Sistema de config
- **O que é:** salvar configurações do cheat (hotkeys, cores do ESP, FOV do aimbot) em arquivo encriptado pra não perder toda vez.
- **O que fazer:** JSON encriptado com XOR da machine GUID. Salvar em %APPDATA% com nome genérico.
- **Complexidade:** baixa. ~100 linhas.
