[README1.md](https://github.com/user-attachments/files/35960201/README1.md)
# SA Damage Multiplier

🌐 **Language / Idioma:** [Português (BR)](#português-br) · [English](#english)

---

<a id="português-br"></a>

# 🇧🇷 Português (BR)

Um mod para GTA San Andreas que permite personalizar o multiplicador de dano causado pelo jogador, oferecendo controle sobre a intensidade dos ataques e diferentes categorias de armas.

## ✨ Recursos

- Multiplicador de dano configurável de **0.1x até 100x**.
- Afeta somente o dano causado **pelo jogador**. O dano que você recebe não muda.
- Suporte a armas de fogo.
- Suporte a armas corpo a corpo.
- Suporte a explosivos.
- Opção para habilitar dano ambiental (veículos, atropelamentos, quedas, afogamento).
- Configuração simples através de arquivo `.ini`.
- Não é necessário recompilar o mod para alterar os valores.

## 📥 Instalação

### Requisitos

- GTA San Andreas.
- [Essentials da MixMods](https://www.mixmods.com.br/).
- Executável do GTA San Andreas na versão **1.0 US**.

### Passo a passo

1. Baixe a versão mais recente na seção [Releases](../../releases).
2. Extraia o conteúdo do arquivo `.zip`.
3. Copie `SA_DamageMultiplier.asi` e `SA_DamageMultiplier.ini` para a pasta principal do GTA San Andreas, onde está localizado o `gta_sa.exe`.
4. Inicie o jogo.

> **Atenção — versão Steam:** a versão Steam precisa passar por downgrade para a versão 1.0 US antes de utilizar o mod. O mod não foi desenvolvido nem testado para outras versões do executável.

## ⚙️ Configuração

Todas as configurações são feitas pelo arquivo `SA_DamageMultiplier.ini`. Você pode alterar os valores com o jogo fechado; não é necessário recompilar o mod.

### Exemplo de configuração

```ini
[Damage]
Enabled=1
Multiplier=2.0
MaxMultiplier=10.0

[AffectedDamage]
Firearms=1
Melee=1
Explosives=1
Environmental=0

[General]
LogEnabled=1
```

### Multiplicador de dano

| Valor | Efeito |
|---|---|
| `0.5` | Metade do dano normal |
| `1.0` | Dano original do jogo |
| `1.5` | Dano levemente aumentado |
| `2.0` | Dobro do dano |
| `3.0` | Triplo do dano |
| `5.0` | Cinco vezes o dano |
| `10.0` | Dez vezes o dano |
| `100.0` | Dano extremamente elevado |

- `Multiplier`: define o multiplicador utilizado.
- `MaxMultiplier`: define o limite configurável, respeitando o teto máximo de 100x. O `Multiplier` nunca passa dele, então para usar valores acima do padrão `10.0`, aumente também o `MaxMultiplier`.
- `Enabled`: ativa (`1`) ou desativa (`0`) o mod.

**Dica:** comece com `Multiplier=1.5` ou `Multiplier=2.0` e ajuste aos poucos. Multiplicadores altos podem fazer muitos inimigos morrerem com um único ataque.

### Categorias de dano

- `Firearms`: armas de fogo.
- `Melee`: armas corpo a corpo.
- `Explosives`: explosivos.
- `Environmental`: categoria ambiental (veículos, atropelamentos, quedas e afogamento), conforme implementada pelo mod.

Use `1` para ativar uma categoria e `0` para desativá-la.

`LogEnabled=1` habilita a geração do arquivo `SA_DamageMultiplier.log`, útil para diagnóstico.

## ⚠️ Compatibilidade e observações

- Desenvolvido para o executável **GTA San Andreas 1.0 US**.
- A versão Steam exige downgrade para 1.0 US.
- O mod deve ser instalado na pasta principal do jogo, junto ao `gta_sa.exe`.
- Compatibilidade com outros mods que modificam o sistema de dano não é garantida.
- Faça backup dos seus arquivos antes de instalar ou atualizar mods.

## 🛠️ Desenvolvimento

Projeto desenvolvido em C++ como biblioteca ASI, utilizando MinHook para interceptação de funções do jogo.

## 📜 Créditos e licença

- **Desenvolvimento:** UrekZin
- **MinHook:** Tsuda Kageyu — licença BSD 2-Clause.

O MinHook é um projeto de terceiros e mantém seus próprios termos de licença.

## 📦 Downloads

Acesse [Releases](../../releases) para baixar a versão mais recente.

[↑ Voltar ao topo](#sa-damage-multiplier)

---

<a id="english"></a>

# 🇺🇸 English

A mod for GTA San Andreas that lets you customize the damage multiplier applied to attacks made by the player, giving you control over the intensity of different weapon categories.

## ✨ Features

- Configurable damage multiplier from **0.1x up to 100x**.
- Only affects damage dealt **by the player**. Damage you receive is unchanged.
- Firearms support.
- Melee weapons support.
- Explosives support.
- Optional environmental damage (vehicles, run-overs, falls, drowning).
- Simple configuration through an `.ini` file.
- No need to recompile the mod to change values.

## 📥 Installation

### Requirements

- GTA San Andreas.
- [MixMods Essentials](https://www.mixmods.com.br/).
- GTA San Andreas executable in version **1.0 US**.

### Step by step

1. Download the latest version from the [Releases](../../releases) section.
2. Extract the contents of the `.zip` file.
3. Copy `SA_DamageMultiplier.asi` and `SA_DamageMultiplier.ini` to the main GTA San Andreas folder, where `gta_sa.exe` is located.
4. Start the game.

> **Warning — Steam version:** the Steam version must be downgraded to version 1.0 US before using this mod. The mod was not designed or tested for other executable versions.

## ⚙️ Configuration

All settings are made in the `SA_DamageMultiplier.ini` file. You can change the values while the game is closed; there is no need to recompile the mod.

### Example configuration

```ini
[Damage]
Enabled=1
Multiplier=2.0
MaxMultiplier=10.0

[AffectedDamage]
Firearms=1
Melee=1
Explosives=1
Environmental=0

[General]
LogEnabled=1
```

### Damage multiplier

| Value | Effect |
|---|---|
| `0.5` | Half of normal damage |
| `1.0` | Original game damage |
| `1.5` | Slightly increased damage |
| `2.0` | Double damage |
| `3.0` | Triple damage |
| `5.0` | Five times the damage |
| `10.0` | Ten times the damage |
| `100.0` | Extremely high damage |

- `Multiplier`: sets the multiplier used.
- `MaxMultiplier`: sets the configurable limit, up to a hard cap of 100x. `Multiplier` can never go above it, so to use values higher than the default `10.0`, raise `MaxMultiplier` too.
- `Enabled`: turns the mod on (`1`) or off (`0`).

**Tip:** start with `Multiplier=1.5` or `Multiplier=2.0` and adjust gradually. High multipliers can make many enemies die in a single hit.

### Damage categories

- `Firearms`: firearms.
- `Melee`: melee weapons.
- `Explosives`: explosives.
- `Environmental`: environmental category (vehicles, run-overs, falls and drowning), as implemented by the mod.

Use `1` to enable a category and `0` to disable it.

`LogEnabled=1` enables the `SA_DamageMultiplier.log` file, useful for troubleshooting.

## ⚠️ Compatibility and notes

- Built for the **GTA San Andreas 1.0 US** executable.
- The Steam version requires a downgrade to 1.0 US.
- The mod must be installed in the main game folder, next to `gta_sa.exe`.
- Compatibility with other mods that change the damage system is not guaranteed.
- Back up your files before installing or updating mods.

## 🛠️ Development

Written in C++ as an ASI library, using MinHook to intercept game functions.

## 📜 Credits and license

- **Development:** UrekZin
- **MinHook:** Tsuda Kageyu — BSD 2-Clause license.

MinHook is a third-party project and keeps its own license terms.

## 📦 Downloads

Go to [Releases](../../releases) to download the latest version.

[↑ Back to top](#sa-damage-multiplier)

---

**SA Damage Multiplier** — personalize o dano do seu GTA San Andreas / customize the damage in your GTA San Andreas.
