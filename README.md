# Chesslang

```
term = <input> | variable | literal
expression = term | term + term | ...
rel = term < term | ...
assign = varable = expression
instr = assign | <if> rel <then> instr | <goto> :label | <output> term
label = :label
```


