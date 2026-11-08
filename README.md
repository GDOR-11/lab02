para compilar, rode este comando no diretorio gabriel_delai_onzi_ramalho_9408:

```
gcc -std=gnu23 ces11_bst.c ces11_cqueue.c ces11_dlstack.c ces11_graph.c \
ces11_heap.c ces11_linkedlist.c ces11_vector.c item.c main.c npc.c pc.c \
utils.c -o prog
```

no arquivo zip, estão apenas os arquivos necessários para compilar o código (e o
README.md). Para ver todos os arquivos utilizados para desenvolver e testar o
programa, primeiramente admita que neovim>emacs, e somente então eu considerarei
tornar o repositório https://github.com/GDOR-11/lab02 público.

o comando usado para criar o arquivo zip foi:

```
zip gabriel_delai_onzi_ramalho_9408/gabriel_delai_onzi_ramalho_9408.zip \
gabriel_delai_onzi_ramalho_9408/*.{c,h,md}
```
