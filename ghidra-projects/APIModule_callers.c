# Ghidra address decompilations

Generated for local callgraph reconnaissance.

## 0x180209dd0 - FUN_180209dd0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180209dd0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  code *pcVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined1 auStack_b8 [32];
  undefined4 local_98;
  undefined8 *local_90;
  undefined4 local_88;
  undefined8 *local_80;
  undefined4 local_78;
  undefined4 local_68;
  longlong local_60;
  longlong lStack_58;
  longlong local_50;
  undefined8 *local_48;
  undefined8 *local_40;
  undefined8 *local_38;
  ulonglong local_30;

  local_30 = DAT_180496b80 ^ (ulonglong)auStack_b8;
  local_68 = 0;
  local_48 = param_1;
  local_40 = param_2;
  local_38 = param_3;
  if ((ulonglong)param_2[2] < 0x20) {
    FUN_1802001f0("AES key length is too short for aes_encryptA (minimum 32 bytes required).");
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
  }
  else {
    local_60 = 0;
    lStack_58 = 0;
    local_50 = 0;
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
    local_88 = 0x10;
    local_98 = 0x20;
    FUN_1802085d0(&local_60,L"ChainingModeCBC",param_3,local_90);
    lVar2 = local_60;
    if ((local_60 == lStack_58) && (param_3[2] != 0)) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      FUN_180007360(param_1,&DAT_1803f5d5d,0);
    }
    else {
      uVar6 = lStack_58 - local_60;
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0xf;
      *(undefined1 *)param_1 = 0;
      local_68 = 2;
      FUN_1801a72c0(param_1,uVar6 * 2,0);
      uVar4 = 0;
      if (uVar6 != 0) {
        do {
          puVar3 = param_1;
          if (0xf < (ulonglong)param_1[3]) {
            puVar3 = (undefined8 *)*param_1;
          }
          *(char *)((longlong)puVar3 + uVar4 * 2) =
               "0123456789ABCDEF"[*(byte *)(uVar4 + lVar2) >> 4];
          puVar3 = param_1;
          if (0xf < (ulonglong)param_1[3]) {
            puVar3 = (undefined8 *)*param_1;
          }
          *(char *)((longlong)puVar3 + uVar4 * 2 + 1) =
               "0123456789ABCDEF"[*(byte *)(uVar4 + lVar2) & 0xf];
          uVar4 = uVar4 + 1;
        } while (uVar4 < uVar6);
      }
    }
    if (lVar2 != 0) {
      uVar4 = local_50 - lVar2;
      lVar5 = lVar2;
      if (0xfff < uVar4) {
        lVar5 = *(longlong *)(lVar2 + -8);
        if (0x1f < (lVar2 - lVar5) - 8U) {
          pcVar1 = (code *)swi(0x29);
          (*pcVar1)(5);
          pcVar1 = (code *)swi(3);
          puVar3 = (undefined8 *)(*pcVar1)();
          return puVar3;
        }
        uVar4 = uVar4 + 0x27;
      }
      FUN_18027ac90(lVar5,uVar4);
    }
  }
  FUN_1800079e0(param_2);
  FUN_1800079e0(param_3);
  return param_1;
}


```

## 0x18020a8c0 - FUN_18020a8c0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_18020a8c0(undefined8 *param_1,undefined8 param_2,undefined8 param_3)

{
  code *pcVar1;
  undefined8 ***pppuVar2;
  longlong lVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined1 *puVar6;
  ulonglong uVar7;
  undefined1 auStack_f8 [8];
  undefined1 auStack_f0 [24];
  int local_d8;
  undefined8 local_d0;
  undefined4 local_c8;
  undefined8 *local_c0;
  undefined4 local_b8;
  undefined4 local_a8;
  undefined8 ***local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  ulonglong local_88;
  longlong local_80;
  longlong lStack_78;
  longlong local_70;
  undefined8 *local_68;
  undefined8 local_60;
  longlong local_58;
  longlong lStack_50;
  longlong local_48;
  ulonglong local_40;

  local_40 = DAT_180496b80 ^ (ulonglong)auStack_f8;
  local_a8 = 0;
  local_58 = 0;
  lStack_50 = 0;
  local_48 = 0;
  local_68 = param_1;
  local_60 = param_2;
  FUN_180208240(&local_58);
  puVar6 = auStack_f8;
  if (((local_58 == lStack_50) ||
      (puVar6 = auStack_f8, ((lStack_50 - local_58) - 0x10U & 0xffffffffffffffe7) != 0)) ||
     (puVar6 = auStack_f8, lStack_50 - local_58 == 0x28)) {
LAB_18020aa79:
    *(undefined8 *)(puVar6 + -8) = 0x18020aa8b;
    FUN_1800084e0(param_3,&DAT_1803f5d5d,0);
  }
  else {
    local_80 = 0;
    lStack_78 = 0;
    local_70 = 0;
    local_b8 = *(undefined4 *)(param_1 + 2);
    if ((ulonglong)param_1[3] < 0x10) {
      local_c0 = param_1;
    }
    else {
      local_c0 = (undefined8 *)*param_1;
    }
    local_d8 = (int)lStack_50 - (int)local_58;
    local_c8 = 0;
    local_d0 = 0;
    FUN_1802085d0(&local_80,L"ChainingModeECB");
    lVar3 = local_80;
    uVar7 = lStack_78 - local_80;
    uStack_98 = 0;
    local_90 = 0;
    local_88 = 0xf;
    local_a0 = (undefined8 ***)0x0;
    local_a8 = 1;
    FUN_1801a72c0(&local_a0,uVar7 * 2,0);
    uVar4 = 0;
    if (uVar7 != 0) {
      do {
        pppuVar2 = &local_a0;
        if (0xf < local_88) {
          pppuVar2 = local_a0;
        }
        *(char *)((longlong)pppuVar2 + uVar4 * 2) =
             "0123456789ABCDEF"[*(byte *)(uVar4 + lVar3) >> 4];
        pppuVar2 = &local_a0;
        if (0xf < local_88) {
          pppuVar2 = local_a0;
        }
        *(char *)((longlong)pppuVar2 + uVar4 * 2 + 1) =
             "0123456789ABCDEF"[*(byte *)(uVar4 + lVar3) & 0xf];
        uVar4 = uVar4 + 1;
      } while (uVar4 < uVar7);
    }
    FUN_1800065e0(param_3,&local_a0);
    FUN_1800079e0(&local_a0);
    puVar6 = auStack_f8;
    if (lVar3 == 0) goto LAB_18020aa8c;
    uVar4 = local_70 - lVar3;
    lVar5 = lVar3;
    if (0xfff < uVar4) {
      lVar5 = *(longlong *)(lVar3 + -8);
      if (0x1f < (lVar3 - lVar5) - 8U) {
        pcVar1 = (code *)swi(0x29);
        (*pcVar1)(5);
        puVar6 = auStack_f0;
        goto LAB_18020aa79;
      }
      uVar4 = uVar4 + 0x27;
    }
    FUN_18027ac90(lVar5,uVar4);
    puVar6 = auStack_f8;
  }
LAB_18020aa8c:
  if (local_58 != 0) {
    uVar4 = local_48 - local_58;
    lVar3 = local_58;
    if (0xfff < uVar4) {
      lVar3 = *(longlong *)(local_58 + -8);
      if (0x1f < (local_58 - lVar3) - 8U) {
        pcVar1 = (code *)swi(0x29);
        (*pcVar1)(5);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      uVar4 = uVar4 + 0x27;
    }
    *(undefined8 *)(puVar6 + -8) = 0x18020aac2;
    FUN_18027ac90(lVar3,uVar4);
    local_58 = 0;
    lStack_50 = 0;
    local_48 = 0;
  }
  *(undefined8 *)(puVar6 + -8) = 0x18020aad6;
  FUN_1800079e0(param_1);
  *(undefined8 *)(puVar6 + -8) = 0x18020aadf;
  FUN_1800079e0(param_2);
  *(undefined8 *)(puVar6 + -8) = 0x18020aaeb;
  return;
}


```

## 0x180062c80 - FUN_180062c80

```c

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180062c80(longlong param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ushort uVar4;
  wchar_t *pwVar5;
  longlong lVar6;
  char cVar7;
  int iVar8;
  longlong *plVar9;
  undefined8 uVar10;
  size_t sVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  uint uVar15;
  wchar_t ***_Str;
  int *_Str_00;
  undefined1 auStack_1328 [32];
  ulonglong local_1308;
  undefined4 local_12f8;
  undefined4 local_12f4;
  undefined4 local_12f0;
  undefined4 local_12ec;
  undefined4 local_12e8;
  undefined4 local_12e4;
  undefined4 local_12e0;
  undefined4 local_12dc;
  undefined2 local_12d8;
  undefined8 *local_12d0;
  undefined1 *local_12c8;
  longlong local_12c0;
  undefined1 local_12b8 [32];
  longlong local_1298;
  undefined8 local_1290;
  undefined1 local_1288 [32];
  undefined1 local_1268 [16];
  undefined1 local_1258 [32];
  undefined1 local_1238 [32];
  undefined1 local_1218 [32];
  undefined4 local_11f8;
  undefined4 uStack_11f4;
  undefined4 uStack_11f0;
  undefined2 uStack_11ec;
  undefined2 uStack_11ea;
  int local_11e8;
  int iStack_11e4;
  undefined4 uStack_11e0;
  undefined2 uStack_11dc;
  ushort uStack_11da;
  undefined8 local_11d8;
  ulonglong local_11d0;
  undefined4 local_11c8;
  undefined4 uStack_11c4;
  undefined4 uStack_11c0;
  undefined2 uStack_11bc;
  ushort uStack_11ba;
  undefined8 local_11b8;
  undefined8 uStack_11b0;
  longlong local_11a8;
  undefined8 local_1198;
  undefined8 uStack_1190;
  wchar_t *local_1188;
  undefined2 *puStack_1180;
  longlong local_1178;
  undefined8 uStack_1170;
  undefined8 local_1168;
  undefined8 uStack_1160;
  longlong local_1158;
  longlong lStack_1150;
  undefined8 local_1148;
  undefined8 uStack_1140;
  void *local_1138;
  undefined8 uStack_1130;
  undefined8 local_1128;
  undefined8 uStack_1120;
  undefined8 local_1118;
  undefined8 uStack_1110;
  undefined8 *local_1108;
  undefined8 uStack_1100;
  undefined8 local_10f8;
  void *pvStack_10f0;
  undefined8 local_10e8;
  undefined8 uStack_10e0;
  undefined8 local_10d8;
  undefined8 uStack_10d0;
  undefined8 local_10c8;
  undefined8 uStack_10c0;
  undefined8 local_10b8;
  undefined8 local_10b0;
  wchar_t ***local_10a8 [3];
  ulonglong local_1090;
  undefined1 local_1088 [32];
  undefined1 local_1068 [32];
  undefined2 local_1048;
  undefined2 local_1046;
  undefined1 local_1044 [4092];
  ulonglong local_48;
  undefined8 uStack_40;

  uStack_40 = 0x180062ca2;
  local_48 = DAT_180496b80 ^ (ulonglong)auStack_1328;
  lVar1 = param_1 + 0x380;
  local_1298 = lVar1;
  iVar8 = FUN_180277a00(lVar1);
  if (iVar8 != 0) {
                    /* WARNING: Subroutine does not return */
    FUN_180277160(5);
  }
  if (*(int *)(param_1 + 0x3cc) == 0x7fffffff) {
    *(undefined4 *)(param_1 + 0x3cc) = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
    FUN_180277160(6);
  }
  cVar7 = FUN_18012c080(param_1 + 0x300,param_2);
  if (cVar7 != '\0') {
    plVar9 = (longlong *)FUN_180191bd0(param_1 + 0x300,&local_11f8,param_2);
    cVar7 = FUN_18012c080(*plVar9 + 0x30,param_3);
    if (cVar7 != '\0') {
      plVar9 = (longlong *)FUN_180191bd0(param_1 + 0x300,&local_11f8,param_2);
      plVar9 = (longlong *)FUN_1801920f0(*plVar9 + 0x30,local_1268,param_3);
      lVar2 = *plVar9;
      local_12f8 = 0xf03fa06a;
      local_12f4 = 0xb235c781;
      local_12f0 = 0x3722f7d2;
      local_12ec = 0x92dc3631;
      local_12e8 = 0xe508238c;
      local_12e4 = 0xb43ae2b2;
      local_12e0 = 0xca5b3017;
      local_12dc = 0xf547b81e;
      local_12d8 = 0x20e6;
      local_12c0 = lVar2;
      FUN_18012be70(&local_12f8,local_1068);
      uVar10 = FUN_180201d60(local_12b8,local_1068);
      FUN_1800181a0(*(longlong *)(lVar2 + 0x30) + 0x88,uVar10);
      FUN_180007970(local_12b8);
      local_1168 = 0;
      uStack_1160 = 0;
      local_1158 = 0;
      lStack_1150 = 0;
      local_1148 = 0;
      uStack_1140 = 0;
      local_1138 = (void *)0x0;
      uStack_1130 = 0;
      local_1128 = 0;
      uStack_1120 = 0x400;
      local_1118 = 0;
      uStack_1110 = 0;
      local_12d0 = (undefined8 *)FUN_18027a7c0();
      *local_12d0 = 0;
      local_12d0[1] = 0;
      local_12d0[2] = 0;
      local_1158 = FUN_1801a4f80(local_12d0);
      lStack_1150 = local_1158;
      _guard_check_icall(&local_1168);
      lVar6 = local_1158;
      local_1168 = 0;
      uStack_1160 = 0x3000000000000;
      local_12d0 = (undefined8 *)local_1158;
      local_11c8 = 0;
      uStack_11c4 = 0;
      uStack_11c0 = 0;
      uStack_11bc = 0;
      uStack_11ba = 0;
      _guard_check_icall(&local_11c8);
      uStack_11c0 = 0;
      uStack_11bc = 0;
      local_11c8 = 0;
      uStack_11c4 = 0;
      uStack_11ba = 0x1f6;
      uStack_11f4 = 0;
      uStack_11f0 = 0x80425668;
      uStack_11ec = 1;
      uStack_11ea = 0x405;
      local_11f8 = 4;
      FUN_180161280(&local_1168,&local_11f8,&local_11c8,lVar6);
      local_11e8 = 0;
      iStack_11e4 = 0;
      uStack_11e0 = 0;
      uStack_11dc = 0;
      uStack_11da = 0;
      local_11f8 = 0;
      uStack_11f4 = 0;
      uStack_11f0 = 0x80428ef0;
      uStack_11ec = 1;
      uStack_11ea = 0x405;
      _guard_check_icall(&local_11e8);
      local_11e8 = 7;
      iStack_11e4 = uStack_11f4;
      uStack_11e0 = uStack_11f0;
      uStack_11dc = uStack_11ec;
      uStack_11da = 0x405;
      uStack_11f4 = 0;
      uStack_11f0 = 0x80425658;
      uStack_11ec = 1;
      uStack_11ea = 0x405;
      local_11f8 = 7;
      FUN_180161280(&local_1168,&local_11f8,&local_11e8,lVar6);
      local_11f8 = 0;
      uStack_11f4 = 0;
      uStack_11f0 = 0;
      uStack_11ec = 0;
      uStack_11ea = 0;
      _guard_check_icall(&local_11f8);
      local_11f8 = 0;
      uStack_11f4 = 0;
      uStack_11f0 = 0;
      uStack_11ec = 0;
      uStack_11ea = 3;
      local_11e8 = -0x7fbd7430;
      iStack_11e4 = 1;
      uStack_11e0 = 6;
      uVar10 = FUN_180163330(local_12b8,*(longlong *)(lVar2 + 0x30) + 0x88);
      FUN_18011ea70(&local_11f8,&local_11e8,uVar10,lVar6);
      local_1198 = 0;
      uStack_1190 = 0;
      local_1188 = (wchar_t *)0x0;
      puStack_1180 = (undefined2 *)0x0;
      local_1178 = 0;
      uStack_1170 = 0x100;
      local_1108 = &local_1198;
      uStack_1100 = 0;
      local_10f8 = 0;
      pvStack_10f0 = (void *)0x0;
      local_10e8 = 0;
      uStack_10e0 = 0;
      local_10d8 = 0x200;
      uStack_10d0 = 0x144;
      FUN_18011df10(&local_11f8,&local_1108);
      if (local_1178 - (longlong)puStack_1180 < 2) {
        FUN_1801d5490(&local_1198,1);
      }
      pwVar5 = local_1188;
      *puStack_1180 = 0;
      local_10c8 = 0;
      uStack_10c0 = 0;
      local_10b8 = 0;
      local_10b0 = 0;
      sVar11 = wcslen(local_1188);
      FUN_180019460(&local_10c8,pwVar5,sVar11);
      local_12c8 = local_1258;
      uVar10 = FUN_180163330(local_1258,&local_10c8);
      local_1290 = uVar10;
      uVar12 = FUN_180163330(local_1238,*(longlong *)(lVar2 + 0x30) + 0x68);
      local_11b8 = uVar12;
      FUN_180201c00(local_12b8,uVar12);
      FUN_180201c00(local_1288,uVar10);
      local_12c8 = local_1218;
      uVar13 = FUN_1800066d0(local_1218,local_1288);
      uVar14 = FUN_1800066d0(&local_12f8,local_12b8);
      FUN_180208fa0(local_1088,uVar14,uVar13);
      FUN_180201d60(local_10a8,local_1088);
      FUN_1800079e0(local_1088);
      FUN_1800079e0(local_1288);
      FUN_1800079e0(local_12b8);
      FUN_180007970(uVar12);
      FUN_180007970(uVar10);
      local_11c8 = 0;
      uStack_11c4 = 0;
      uStack_11c0 = 0;
      uStack_11bc = 0;
      uStack_11ba = 0;
      _Str = (wchar_t ***)local_10a8;
      if (7 < local_1090) {
        _Str = local_10a8[0];
      }
      sVar11 = wcslen((wchar_t *)_Str);
      local_11e8 = 0;
      iStack_11e4 = 0;
      uStack_11da = (ushort)((ulonglong)_Str >> 0x30) | 0x405;
      uVar4 = uStack_11da;
      uStack_11e0 = SUB84(_Str,0);
      uStack_11dc = (undefined2)((ulonglong)_Str >> 0x20);
      _guard_check_icall(&local_11c8);
      puVar3 = local_12d0;
      local_11c8 = (undefined4)sVar11;
      uStack_11c4 = iStack_11e4;
      uStack_11c0 = uStack_11e0;
      uStack_11bc = uStack_11dc;
      uStack_11ba = uVar4;
      iStack_11e4 = 0;
      uStack_11e0 = 0x80425708;
      uStack_11dc = 1;
      uStack_11da = 0x405;
      local_11e8 = 5;
      FUN_180161280(&local_1168,&local_11e8,&local_11c8,local_12d0);
      lVar2 = local_12c0;
      iVar8 = *(int *)(*(longlong *)(local_12c0 + 0x30) + 200);
      if (0 < iVar8) {
        local_11e8 = 0;
        iStack_11e4 = 0;
        uStack_11e0 = 0;
        uStack_11dc = 0;
        uStack_11da = 0;
        _guard_check_icall(&local_11e8);
        uStack_11e0 = 0;
        uStack_11dc = 0;
        iStack_11e4 = iVar8 >> 0x1f;
        uStack_11da = 0x1f6;
        uStack_11b0 = 0x405000180428f18;
        local_11b8 = 0x10;
        local_11e8 = iVar8;
        FUN_180161280(&local_1168,&local_11b8,&local_11e8,puVar3);
      }
      FUN_180304a60(&local_1048,0,0x1000);
      FUN_18020ca6c(&local_11b8,&local_1168);
      if (local_11a8 == 0) {
        iStack_11e4 = 0;
        uStack_11e0 = 0;
        uStack_11dc = 0;
        uStack_11da = 0;
        local_11d8 = 0;
        local_11d0 = 0xf;
        local_11e8 = 0;
      }
      else {
        FUN_180201560(&local_11e8,&local_11b8,0xfde9);
      }
      _Str_00 = &local_11e8;
      if (0xf < local_11d0) {
        _Str_00 = (int *)CONCAT44(iStack_11e4,local_11e8);
      }
      sVar11 = strlen((char *)_Str_00);
      FUN_1803043b0(local_1044,_Str_00,sVar11);
      uVar15 = (int)sVar11 + 4;
      local_1048 = (undefined2)uVar15;
      local_1046 = 2000;
      local_1308 = (ulonglong)uVar15;
      if (7 < (ulonglong)param_3[3]) {
        param_3 = (undefined8 *)*param_3;
      }
      if (7 < (ulonglong)param_2[3]) {
        param_2 = (undefined8 *)*param_2;
      }
      FUN_1801fcee0(param_1 + 0xb0,param_2,param_3,&local_1048);
      FUN_1800079e0(&local_11e8);
      FUN_180007970(&local_11b8);
      LOCK();
      **(undefined4 **)(lVar2 + 0x30) = 8;
      UNLOCK();
      FUN_180007970(local_10a8);
      FUN_180007970(&local_10c8);
      free(pvStack_10f0);
      FUN_18027ac90(local_10f8,1);
      free(local_1188);
      FUN_18027ac90(uStack_1190,1);
      if (lStack_1150 != 0) {
        _guard_check_icall(&local_1168);
        lVar2 = lStack_1150;
        local_1168 = 0;
        uStack_1160 = 0;
        if (lStack_1150 != 0) {
          FUN_1801c8ff0(lStack_1150);
          FUN_18027ac90(lVar2,0x18);
        }
      }
      free(local_1138);
      FUN_18027ac90(uStack_1140,1);
      FUN_1800079e0(local_1068);
    }
  }
  FUN_180277a90(lVar1);
  return;
}


```
