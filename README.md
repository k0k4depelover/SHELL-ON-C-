# 🐚 SHELL-ON-C-

**SHELL-ON-C-** es un intérprete de shell implementado desde cero en C, diseñado para replicar el comportamiento fundamental de una shell Unix. El proyecto explora los mecanismos internos del OS que permiten la ejecución de comandos, manejo de procesos y comunicación entre ellos.

> 🚧 **En desarrollo activo** — Implementación en curso.

---

## 🎯 Objetivo

Construir un intérprete de comandos funcional que demuestre dominio de:
- Llamadas al sistema POSIX (`fork`, `exec`, `wait`, `pipe`)
- Análisis léxico y parsing de comandos
- Gestión de procesos hijos
- Redirección de I/O y pipes

---

## 🛠️ Stack

| Tecnología | Uso |
|---|---|
| C | Lenguaje principal |
| POSIX API | Procesos y señales |
| Makefile | Compilación |

---

## 🗺️ Roadmap

- [ ] Bucle REPL (Read-Eval-Print Loop)
- [ ] Tokenización y parsing de comandos
- [ ] Ejecución con `fork` + `execvp`
- [ ] Builtin commands (`cd`, `exit`, `echo`)
- [ ] Redirección de I/O (`>`, `<`, `>>`)
- [ ] Pipes (`cmd1 | cmd2`)
- [ ] Variables de entorno

---

## 📦 Compilación (próximamente)

```bash
git clone https://github.com/k0k4depelover/SHELL-ON-C-.git
cd SHELL-ON-C-
make
./shell
```

---

## 📄 Licencia

MIT