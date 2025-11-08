.text

ldi A 10
mov M A 0
ldi A 20
mov M A 1
mov A M 0
mov B A
mov A M 1
add
mov M A 2
mov A M 2
mov B A
ldi A 30
cmp
je %label0
jmp %label1
label0:
mov A M 2
mov B A
ldi A 1
add
mov M A 2
label1:

hlt

.data

