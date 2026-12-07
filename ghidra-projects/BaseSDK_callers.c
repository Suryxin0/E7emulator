# Ghidra address decompilations

Generated for local callgraph reconnaissance.

## 0x1803398c0 - FUN_1803398c0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_1803398c0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  code *pcVar1;
  void *_Memory;
  void *pvVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 auStack_b8 [8];
  undefined1 auStack_b0 [32];
  undefined8 *local_90;
  undefined8 *local_80;
  undefined4 local_78;
  void *local_68;
  void *pvStack_60;
  longlong local_58;
  undefined8 *local_48;
  undefined8 *local_40;
  ulonglong local_38;

  local_38 = DAT_1806efbc0 ^ (ulonglong)auStack_b8;
  local_48 = param_2;
  local_40 = param_3;
  if ((ulonglong)param_2[2] < 0x20) {
    FUN_18032b4b0("AES key length is too short for aes_encryptA (minimum 32 bytes required).");
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
    puVar5 = auStack_b8;
    goto LAB_180339a09;
  }
  local_68 = (void *)0x0;
  pvStack_60 = (void *)0x0;
  local_58 = 0;
  local_78 = *(undefined4 *)(param_3 + 2);
  if ((ulonglong)param_3[3] < 0x10) {
    local_80 = param_3;
  }
  else {
    local_80 = (undefined8 *)*param_3;
  }
  if ((ulonglong)param_2[3] < 0x10) {
    local_90 = param_2;
  }
  else {
    local_90 = (undefined8 *)*param_2;
  }
  FUN_180336f60(&local_68,local_78,param_3,local_90);
  pvVar2 = local_68;
  if ((local_68 == pvStack_60) && (param_3[2] != 0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
  }
  else {
    FUN_180336a60(param_1,local_68,(longlong)pvStack_60 - (longlong)local_68);
  }
  puVar3 = auStack_b8;
  puVar4 = auStack_b8;
  puVar5 = auStack_b8;
  if (pvVar2 == (void *)0x0) goto LAB_180339a09;
  _Memory = pvVar2;
  if ((ulonglong)(local_58 - (longlong)pvVar2) < 0x1000) {
LAB_180339a00:
    puVar4 = puVar3;
  }
  else {
    _Memory = *(void **)((longlong)pvVar2 + -8);
    pvVar2 = (void *)((longlong)pvVar2 + (-8 - (longlong)_Memory));
    if ((void *)0x1f < pvVar2) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(5);
      puVar3 = auStack_b0;
      _Memory = pvVar2;
      goto LAB_180339a00;
    }
  }
  *(undefined8 *)(puVar4 + -8) = 0x180339a08;
  free(_Memory);
  puVar5 = puVar4;
LAB_180339a09:
  *(undefined8 *)(puVar5 + -8) = 0x180339a11;
  FUN_180201958(param_2);
  *(undefined8 *)(puVar5 + -8) = 0x180339a1a;
  FUN_180201958(param_3);
  *(undefined8 *)(puVar5 + -8) = 0x180339a2d;
  return param_1;
}


```

## 0x180339a40 - FUN_180339a40

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180339a40(undefined8 *param_1,undefined8 *param_2,undefined8 param_3)

{
  code *pcVar1;
  void *pvVar2;
  void *pvVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined8 uStack_d0;
  undefined1 auStack_c8 [8];
  undefined1 auStack_c0 [24];
  undefined4 local_a8;
  undefined8 *local_a0;
  longlong local_90;
  int local_88;
  void *local_70;
  longlong lStack_68;
  longlong local_60;
  undefined8 *local_58;
  undefined8 local_50;
  longlong local_48 [4];

  local_48[3] = DAT_1806efbc0 ^ (ulonglong)auStack_c8;
  local_58 = param_2;
  local_50 = param_3;
  if ((ulonglong)param_2[2] < 0x20) {
    FUN_18032b4b0("AES key length is too short for aes_decryptA (minimum 32 bytes required).");
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
    puVar6 = auStack_c8;
    goto LAB_180339c16;
  }
  local_48[0] = 0;
  local_48[1] = 0;
  local_48[2] = 0;
  FUN_180336b50(local_48);
  if (local_48[0] == local_48[1]) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
    puVar6 = auStack_c8;
  }
  else {
    local_70 = (void *)0x0;
    lStack_68 = 0;
    local_60 = 0;
    local_88 = (int)local_48[1] - (int)local_48[0];
    if ((ulonglong)param_2[3] < 0x10) {
      local_a0 = param_2;
    }
    else {
      local_a0 = (undefined8 *)*param_2;
    }
    local_90 = local_48[0];
    local_a8 = 0x20;
    FUN_1803372d0(&local_70);
    pvVar2 = local_70;
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_1801a9a24(param_1,local_70,lStack_68 - (longlong)local_70);
    puVar4 = auStack_c8;
    puVar5 = auStack_c8;
    puVar6 = auStack_c8;
    if (pvVar2 != (void *)0x0) {
      pvVar3 = pvVar2;
      if ((ulonglong)(local_60 - (longlong)pvVar2) < 0x1000) {
LAB_180339bb2:
        puVar5 = puVar4;
      }
      else {
        pvVar3 = *(void **)((longlong)pvVar2 + -8);
        pvVar2 = (void *)((longlong)pvVar2 + (-8 - (longlong)pvVar3));
        if ((void *)0x1f < pvVar2) {
          pcVar1 = (code *)swi(0x29);
          (*pcVar1)(5);
          puVar4 = auStack_c0;
          pvVar3 = pvVar2;
          goto LAB_180339bb2;
        }
      }
      *(undefined8 *)(puVar5 + -8) = 0x180339bba;
      free(pvVar3);
      puVar6 = puVar5;
    }
  }
  pvVar2 = *(void **)(puVar6 + 0x80);
  if (pvVar2 == (void *)0x0) goto LAB_180339c16;
  if ((ulonglong)(*(longlong *)(puVar6 + 0x90) - (longlong)pvVar2) < 0x1000) {
LAB_180339bfa:
    pvVar3 = pvVar2;
  }
  else {
    pvVar3 = *(void **)((longlong)pvVar2 + -8);
    if (0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3))) {
      pcVar1 = (code *)swi(0x29);
      pvVar2 = (void *)(*pcVar1)(5);
      puVar6 = puVar6 + 8;
      goto LAB_180339bfa;
    }
  }
  *(undefined8 *)(puVar6 + -8) = 0x180339c02;
  free(pvVar3);
  *(undefined8 *)(puVar6 + 0x90) = 0;
  *(undefined8 *)(puVar6 + 0x80) = 0;
  *(undefined8 *)(puVar6 + 0x88) = 0;
LAB_180339c16:
  *(undefined8 *)(puVar6 + -8) = 0x180339c1e;
  FUN_180201958(param_2);
  *(undefined8 *)(puVar6 + -8) = 0x180339c27;
  FUN_180201958(param_3);
  *(undefined8 *)(puVar6 + -8) = 0x180339c3a;
  return param_1;
}


```

## 0x18033a6b0 - FUN_18033a6b0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_18033a6b0(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  code *pcVar1;
  void *pvVar2;
  void *pvVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined8 uStack_d0;
  undefined1 auStack_c8 [8];
  undefined1 auStack_c0 [24];
  undefined4 local_a8;
  undefined8 *local_a0;
  longlong local_90;
  int local_88;
  void *local_70;
  longlong lStack_68;
  longlong local_60;
  undefined8 *local_58;
  longlong local_50;
  longlong lStack_48;
  undefined8 local_40;
  ulonglong local_38;

  local_38 = DAT_1806efbc0 ^ (ulonglong)auStack_c8;
  local_58 = param_1;
  if (param_3[2] == 0x10) {
    if (((*(longlong *)(param_2 + 0x10) - 0x10U & 0xffffffffffffffe7) == 0) &&
       (*(longlong *)(param_2 + 0x10) != 0x28)) {
      local_50 = 0;
      lStack_48 = 0;
      local_40 = 0;
      FUN_180336770(&local_50);
      if (local_50 == lStack_48) {
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
        FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
        puVar6 = auStack_c8;
      }
      else {
        local_70 = (void *)0x0;
        lStack_68 = 0;
        local_60 = 0;
        local_88 = (int)lStack_48 - (int)local_50;
        if (0xf < (ulonglong)param_3[3]) {
          param_3 = (undefined8 *)*param_3;
        }
        local_a8 = *(undefined4 *)(param_2 + 0x10);
        local_90 = local_50;
        local_a0 = param_3;
        FUN_1803372d0(&local_70);
        pvVar2 = local_70;
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
        FUN_1801a9a24(param_1,local_70,lStack_68 - (longlong)local_70);
        puVar4 = auStack_c8;
        puVar5 = auStack_c8;
        puVar6 = auStack_c8;
        if (pvVar2 != (void *)0x0) {
          pvVar3 = pvVar2;
          if ((ulonglong)(local_60 - (longlong)pvVar2) < 0x1000) {
LAB_18033a80d:
            puVar5 = puVar4;
          }
          else {
            pvVar3 = *(void **)((longlong)pvVar2 + -8);
            pvVar2 = (void *)((longlong)pvVar2 + (-8 - (longlong)pvVar3));
            if ((void *)0x1f < pvVar2) {
              pcVar1 = (code *)swi(0x29);
              (*pcVar1)(5);
              puVar4 = auStack_c0;
              pvVar3 = pvVar2;
              goto LAB_18033a80d;
            }
          }
          *(undefined8 *)(puVar5 + -8) = 0x18033a815;
          free(pvVar3);
          puVar6 = puVar5;
        }
      }
      pvVar2 = *(void **)(puVar6 + 0x78);
      if (pvVar2 != (void *)0x0) {
        if (0xfff < (ulonglong)(*(longlong *)(puVar6 + 0x88) - (longlong)pvVar2)) {
          pvVar3 = *(void **)((longlong)pvVar2 + -8);
          if ((ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)) < 0x20) {
            *(undefined8 *)(puVar6 + -8) = 0x18033a84e;
            free(pvVar3);
            goto LAB_18033a881;
          }
          pcVar1 = (code *)swi(0x29);
          pvVar2 = (void *)(*pcVar1)(5);
          puVar6 = puVar6 + 8;
        }
        *(undefined8 *)(puVar6 + -8) = 0x18033a85f;
        free(pvVar2);
      }
      goto LAB_18033a881;
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  else {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  FUN_1801a9a24(param_1,&DAT_1805c0ae9,0);
  puVar6 = auStack_c8;
LAB_18033a881:
  *(undefined8 *)(puVar6 + -8) = 0x18033a894;
  return param_1;
}


```

## 0x180339690 - FUN_180339690

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180339690(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  code *pcVar2;
  void *pvVar3;
  ulonglong uVar4;
  ulonglong **ppuVar5;
  ulonglong ***pppuVar6;
  ulonglong uVar7;
  void *_Memory;
  ulonglong ****ppppuVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined8 uStack_f0;
  undefined1 auStack_e8 [8];
  undefined1 auStack_e0 [24];
  ulonglong ***local_c8;
  ulonglong ***pppuStack_c0;
  ulonglong local_b8;
  ulonglong local_b0;
  undefined8 local_a0;
  undefined8 local_90;
  undefined1 local_88;
  undefined7 uStack_87;
  undefined8 local_78;
  ulonglong local_70;
  ulonglong ****local_68 [2];
  ulonglong local_58;
  ulonglong local_50;
  ulonglong local_48;

  local_48 = DAT_1806efbc0 ^ (ulonglong)auStack_e8;
  local_a0 = param_1;
  local_90 = param_3;
  FUN_18032e2c0(local_68,param_3);
  puVar10 = auStack_e8;
  local_c8 = (ulonglong ***)0x0;
  pppuStack_c0 = (ulonglong ***)0x0;
  local_b8 = 0;
  local_b0 = 0;
  ppppuVar8 = (ulonglong ****)local_68;
  if (0xf < local_50) {
    ppppuVar8 = local_68[0];
  }
  if (0x7fffffffffffffff < local_58) goto LAB_1803398a7;
  if (local_58 < 0x10) {
    local_b8 = local_58;
    local_b0 = 0xf;
    local_c8 = *ppppuVar8;
    pppuStack_c0 = ppppuVar8[1];
LAB_1803397bf:
    FUN_180338fb0(local_a0,&local_88,&local_c8);
    FUN_18032e4e0(param_2,&local_88,0xfde9);
    if (0xf < local_70) {
      pvVar3 = (void *)CONCAT71(uStack_87,local_88);
      _Memory = pvVar3;
      if ((0xfff < local_70 + 1) &&
         (_Memory = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)_Memory)))) goto LAB_180339899;
      free(_Memory);
    }
    puVar9 = auStack_e8;
    local_78 = 0;
    local_70 = 0xf;
    local_88 = 0;
    if (local_50 < 0x10) {
LAB_180339867:
      FUN_180201764(param_3);
      return param_2;
    }
    ppppuVar8 = local_68[0];
    if ((local_50 + 1 < 0x1000) ||
       (ppppuVar8 = (ulonglong ****)local_68[0][-1],
       (ulonglong)((longlong)local_68[0] + (-8 - (longlong)ppppuVar8)) < 0x20)) {
      free(ppppuVar8);
      goto LAB_180339867;
    }
  }
  else {
    uVar4 = local_58 | 0xf;
    if (uVar4 < 0x8000000000000000) {
      if (uVar4 < 0x16) {
        uVar4 = 0x16;
      }
      uVar1 = uVar4 + 1;
      pppuVar6 = (ulonglong ***)0x0;
      if (uVar1 != 0) {
        if (0xfff < uVar1) {
          uVar7 = uVar4 + 0x28;
          if (uVar7 <= uVar1) {
                    /* WARNING: Subroutine does not return */
            FUN_180006de0();
          }
          goto LAB_18033974e;
        }
        pppuVar6 = (ulonglong ***)FUN_1803cb150(uVar1);
      }
LAB_1803397a4:
      local_b8 = local_58;
      local_c8 = pppuVar6;
      local_b0 = uVar4;
      FUN_180454c70(pppuVar6,ppppuVar8,local_58 + 1);
      goto LAB_1803397bf;
    }
    uVar7 = 0x8000000000000027;
    uVar4 = 0x7fffffffffffffff;
LAB_18033974e:
    ppuVar5 = (ulonglong **)FUN_1803cb150(uVar7);
    if (ppuVar5 != (ulonglong **)0x0) {
      pppuVar6 = (ulonglong ***)((longlong)ppuVar5 + 0x27U & 0xffffffffffffffe0);
      pppuVar6[-1] = ppuVar5;
      goto LAB_1803397a4;
    }
LAB_180339899:
    pcVar2 = (code *)swi(0x29);
    (*pcVar2)(5);
    puVar9 = auStack_e0;
  }
  pcVar2 = (code *)swi(0x29);
  (*pcVar2)(5);
  puVar10 = puVar9 + 8;
LAB_1803398a7:
                    /* WARNING: Subroutine does not return */
  *(undefined **)(puVar10 + -8) = &UNK_1803398ac;
  FUN_180006e8c();
}


```
