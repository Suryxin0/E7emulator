# Ghidra address decompilations

Generated for local callgraph reconnaissance.

## 0x180240c40 - FUN_180240c40

```c

undefined8 FUN_180240c40(longlong param_1,undefined8 param_2,int param_3)

{
  uint *puVar1;
  longlong lVar2;

  if (param_3 == 4) {
    FUN_1802424d0();
  }
  else {
    if (param_3 == 0x100) {
      lVar2 = *(longlong *)(param_1 + 0x10);
      *(undefined8 *)(*(longlong *)(param_1 + 0x18) + 400 + (longlong)*(int *)(param_1 + 0x20) * 8)
           = *(undefined8 *)(lVar2 + 0x98);
      FUN_180242560(param_1,param_2);
      puVar1 = (uint *)(lVar2 + 0x150);
      *puVar1 = *puVar1 | 0x10;
      FUN_1802424d0(param_1,param_2);
      return 0;
    }
    if (param_3 == 0x101) {
      *(undefined8 *)(*(longlong *)(param_1 + 0x10) + 0x98) = 0xffffffffffffffff;
      return 0;
    }
  }
  return 0;
}


```

## 0x180240cf0 - FUN_180240cf0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180240cf0(longlong *param_1,longlong param_2,undefined1 *param_3)

{
  longlong lVar1;
  int iVar2;
  char *pcVar3;
  undefined1 auStack_58 [32];
  ulonglong local_38;
  uint local_30;
  ulonglong local_28;

  local_28 = DAT_180496b80 ^ (ulonglong)auStack_58;
  lVar1 = param_1[2];
  *param_3 = 0;
  if ((lVar1 != 0) && (local_38 = *(ulonglong *)(lVar1 + 0x98), local_38 != 0xffffffffffffffff)) {
    local_30 = 0x700;
    iVar2 = FUN_18024bdf0(&local_38,1,0);
    if (iVar2 < 0) {
      if (param_2 == 0) {
        return 0;
      }
      if ((*(uint *)(param_2 + 0x798) & 0x100000) == 0) {
        return 0;
      }
      if ((*(longlong *)(param_2 + 0x1030) != 0) &&
         (*(int *)(*(longlong *)(param_2 + 0x1030) + 8) < 1)) {
        return 0;
      }
      if (*(int *)(*param_1 + 0xc) < 1) {
        return 0;
      }
      pcVar3 = "is_alive: poll error, assume dead";
    }
    else {
      if (iVar2 == 0) {
        if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
            ((*(longlong *)(param_2 + 0x1030) == 0 ||
             (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
           (0 < *(int *)(*param_1 + 0xc))) {
          FUN_18023be60(param_2,param_1,"is_alive: poll timeout, assume alive");
        }
        return 1;
      }
      if ((local_30 & 0x4070000) == 0) {
        if (((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
           (((*(longlong *)(param_2 + 0x1030) == 0 ||
             (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))) && (0 < *(int *)(*param_1 + 0xc)))
           )) {
          FUN_18023be60(param_2,param_1,"is_alive: valid events, looks alive");
        }
        *param_3 = 1;
        return 1;
      }
      if (param_2 == 0) {
        return 0;
      }
      if ((*(uint *)(param_2 + 0x798) & 0x100000) == 0) {
        return 0;
      }
      if ((*(longlong *)(param_2 + 0x1030) != 0) &&
         (*(int *)(*(longlong *)(param_2 + 0x1030) + 8) < 1)) {
        return 0;
      }
      if (*(int *)(*param_1 + 0xc) < 1) {
        return 0;
      }
      pcVar3 = "is_alive: err/hup/etc events, assume dead";
    }
    FUN_18023be60(param_2,param_1,pcVar3);
  }
  return 0;
}


```

## 0x180232ad0

Function not found.

## 0x180240e80 - FUN_180240e80

```c

undefined8
FUN_180240e80(longlong param_1,undefined8 param_2,undefined8 param_3,uint *param_4,longlong *param_5
             )

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  byte *pbVar5;

  if ((int)param_3 - 2U < 0xd) {
    pbVar5 = *(byte **)(param_1 + 0x10);
    switch((int)param_3) {
    case 2:
      if ((pbVar5[0x150] & 1) == 0) {
        *param_4 = 0xffffffff;
        return 0;
      }
      lVar2 = FUN_180247620(pbVar5 + 0x128,pbVar5 + 0x108);
      uVar4 = 0x7fffffff;
      if (lVar2 < 0x7fffffff) {
        uVar4 = (uint)lVar2;
      }
      *param_4 = uVar4;
      return 0;
    case 3:
      *param_5 = *(longlong *)(pbVar5 + 0x98);
      return 0;
    case 4:
      if (((*pbVar5 == 4) || (*pbVar5 == 5)) && ((pbVar5[0x150] & 1) != 0)) {
        lVar2 = *(longlong *)(pbVar5 + 0x130);
        *param_5 = *(longlong *)(pbVar5 + 0x128);
        param_5[1] = lVar2;
        return 0;
      }
      lVar2 = *(longlong *)(pbVar5 + 0x120);
      *param_5 = *(longlong *)(pbVar5 + 0x118);
      param_5[1] = lVar2;
      return 0;
    case 8:
      *param_4 = 0;
      lVar2 = *(longlong *)(pbVar5 + 0xa8);
      *param_5 = *(longlong *)(pbVar5 + 0xa0);
      param_5[1] = lVar2;
      lVar2 = *(longlong *)(pbVar5 + 0xb8);
      param_5[2] = *(longlong *)(pbVar5 + 0xb0);
      param_5[3] = lVar2;
      lVar2 = *(longlong *)(pbVar5 + 200);
      param_5[4] = *(longlong *)(pbVar5 + 0xc0);
      param_5[5] = lVar2;
      lVar2 = *(longlong *)(pbVar5 + 0xd8);
      param_5[6] = *(longlong *)(pbVar5 + 0xd0);
      param_5[7] = lVar2;
      lVar2 = *(longlong *)(pbVar5 + 0xe8);
      param_5[8] = *(longlong *)(pbVar5 + 0xe0);
      param_5[9] = lVar2;
      lVar2 = *(longlong *)(pbVar5 + 0xf8);
      param_5[10] = *(longlong *)(pbVar5 + 0xf0);
      param_5[0xb] = lVar2;
      *(undefined2 *)(param_5 + 0xc) = *(undefined2 *)(pbVar5 + 0x100);
      return 0;
    case 10:
      pbVar5 = pbVar5 + 8;
      if ((*(byte *)(param_1 + 0x24) & 1) == 0) {
        pbVar5 = (byte *)0x0;
      }
      *param_5 = (longlong)pbVar5;
      return 0;
    case 0xe:
      *param_4 = (uint)*pbVar5;
      return 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 8);
  if (plVar1 == (longlong *)0x0) {
    return 0x30;
  }
                    /* WARNING: Could not recover jumptable at 0x000180240ff8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar3 = (**(code **)(*plVar1 + 0x68))(plVar1,param_2,param_3,param_4);
  return uVar3;
}


```
