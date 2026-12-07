# Ghidra selected function decompilations

Generated locally for protocol-boundary reconnaissance.

## FUN_180049640 @ 180049640

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180049640(undefined8 *param_1,undefined2 param_2,byte param_3,undefined8 param_4,
                  undefined8 param_5,undefined8 param_6,undefined8 *param_7)

{
  int iVar1;
  undefined8 *puVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  undefined8 ****ppppuVar9;
  undefined1 auStack_218 [32];
  undefined8 local_1f8;
  undefined8 local_1f0;
  undefined8 local_1e8;
  byte local_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  longlong local_1b0;
  longlong local_1a8;
  longlong local_1a0;
  undefined1 local_198 [32];
  undefined8 ****local_178;
  longlong lStack_170;
  longlong local_168;
  ulonglong uStack_160;
  undefined8 ****local_158 [3];
  undefined8 local_140;
  longlong local_138;
  undefined1 local_130 [128];
  undefined **local_b0 [13];
  ulonglong local_48;

  local_48 = DAT_180496b80 ^ (ulonglong)auStack_218;
  local_1d8 = param_3;
  puVar2 = (undefined8 *)FUN_180049520(&local_1d0,param_6);
  if (7 < (ulonglong)puVar2[3]) {
    puVar2 = (undefined8 *)*puVar2;
  }
  local_1f8 = (ulonglong)local_1f8._4_4_ << 0x20;
  lVar3 = WinHttpOpen(puVar2,0,0,0);
  local_1b0 = lVar3;
  FUN_180007970(&local_1d0);
  if (lVar3 != 0) {
    local_1f8 = CONCAT44(local_1f8._4_4_,5000);
    WinHttpSetTimeouts(lVar3,5000,5000,5000);
    if (7 < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    lVar4 = WinHttpConnect(lVar3,param_1,param_2,0);
    local_1a8 = lVar4;
    if (lVar4 == 0) {
      WinHttpCloseHandle(lVar3);
    }
    else {
      uVar5 = FUN_180049520(local_198,param_4);
      puVar2 = (undefined8 *)FUN_180019530(uVar5,0,L"/api/",5);
      local_1d0 = *puVar2;
      uStack_1c8 = puVar2[1];
      local_1c0 = puVar2[2];
      uStack_1b8 = puVar2[3];
      *(undefined2 *)puVar2 = 0;
      puVar2[2] = 0;
      puVar2[3] = 7;
      plVar6 = (longlong *)FUN_180019640(&local_1d0,L"/envelope/",10);
      local_178 = (undefined8 ****)*plVar6;
      lStack_170 = plVar6[1];
      local_168 = plVar6[2];
      uStack_160 = plVar6[3];
      *(undefined2 *)plVar6 = 0;
      plVar6[2] = 0;
      plVar6[3] = 7;
      FUN_180007970(&local_1d0);
      FUN_180007970(local_198);
      ppppuVar9 = &local_178;
      if (7 < uStack_160) {
        ppppuVar9 = local_178;
      }
      local_1e8 = CONCAT44(local_1e8._4_4_,(uint)local_1d8 << 0x17);
      local_1f0 = 0;
      local_1f8 = 0;
      lVar7 = WinHttpOpenRequest(lVar4,L"POST",ppppuVar9,0);
      local_1a0 = lVar7;
      if (lVar7 == 0) {
        FUN_180007970(&local_178);
        WinHttpCloseHandle(lVar4);
        WinHttpCloseHandle(lVar3);
      }
      else {
        FUN_180304a60(&local_138,0,0xe8);
        FUN_180018520(&local_138);
        uVar5 = FUN_1800172a0(&local_138,L"X-Sentry-Auth: Sentry sentry_version=7, sentry_key=");
        puVar2 = (undefined8 *)FUN_180049520(&local_1d0,param_5);
        if ((ulonglong)puVar2[3] < 8) {
          puVar8 = puVar2;
        }
        else {
          puVar8 = (undefined8 *)*puVar2;
        }
        uVar5 = FUN_180019900(uVar5,puVar8,puVar2[2]);
        uVar5 = FUN_1800172a0(uVar5,L", sentry_client=");
        puVar2 = (undefined8 *)FUN_180049520(local_198,param_6);
        if ((ulonglong)puVar2[3] < 8) {
          puVar8 = puVar2;
        }
        else {
          puVar8 = (undefined8 *)*puVar2;
        }
        uVar5 = FUN_180019900(uVar5,puVar8,puVar2[2]);
        FUN_1800172a0(uVar5,L"\r\nContent-Type: application/x-sentry-envelope");
        FUN_180007970(local_198);
        FUN_180007970(&local_1d0);
        FUN_18001a140(local_130,local_158);
        ppppuVar9 = local_158;
        if (7 < local_140) {
          ppppuVar9 = local_158[0];
        }
        WinHttpAddRequestHeaders(lVar7,ppppuVar9,0xffffffff,0xa0000000);
        puVar2 = param_7 + 2;
        if (0xf < (ulonglong)param_7[3]) {
          param_7 = (undefined8 *)*param_7;
        }
        local_1e8 = 0;
        local_1f0 = CONCAT44(local_1f0._4_4_,*(undefined4 *)puVar2);
        local_1f8 = CONCAT44(local_1f8._4_4_,*(undefined4 *)puVar2);
        iVar1 = WinHttpSendRequest(lVar7,0,0,param_7);
        if (iVar1 != 0) {
          WinHttpReceiveResponse(lVar7,0);
        }
        FUN_180007970(local_158);
        *(undefined ***)(local_130 + (longlong)*(int *)(local_138 + 4) + -8) =
             std::basic_ostringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_>::
             vftable;
        *(int *)((longlong)local_158 + (longlong)*(int *)(local_138 + 4) + 0x1c) =
             *(int *)(local_138 + 4) + -0x88;
        FUN_180018cb0(local_130);
        *(undefined ***)(local_130 + (longlong)*(int *)(local_138 + 4) + -8) =
             std::basic_ostream<wchar_t,std::char_traits<wchar_t>_>::vftable;
        *(int *)((longlong)local_158 + (longlong)*(int *)(local_138 + 4) + 0x1c) =
             *(int *)(local_138 + 4) + -0x10;
        local_b0[0] = std::ios_base::vftable;
        FUN_180277ce0(local_b0);
        WinHttpCloseHandle(lVar7);
        FUN_180007970(&local_178);
        WinHttpCloseHandle(lVar4);
        WinHttpCloseHandle(lVar3);
      }
    }
  }
  return;
}


```

## FUN_180015580 @ 180015580

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 * FUN_180015580(longlong param_1,undefined4 *param_2,int *param_3)

{
  int *piVar1;
  char cVar2;
  code *pcVar3;
  undefined1 auVar4 [16];
  undefined4 uVar5;
  undefined4 uVar6;
  longlong *plVar7;
  DWORD DVar8;
  int iVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  longlong lVar13;
  int *piVar14;
  undefined4 *puVar15;
  longlong *plVar16;
  undefined8 uVar17;
  undefined8 *****pppppuVar18;
  wchar_t *pwVar19;
  undefined1 *puVar20;
  undefined1 *puVar21;
  undefined1 *puVar22;
  longlong *plVar23;
  char *pcVar24;
  uint uVar25;
  ulonglong uVar26;
  ulonglong uVar27;
  undefined4 uVar28;
  undefined8 uStack_4c0;
  undefined1 auStack_4b8 [8];
  undefined1 auStack_4b0 [24];
  longlong local_498;
  int local_490 [2];
  undefined8 local_488 [2];
  uint local_478 [4];
  wchar_t *local_468;
  ulonglong local_460;
  undefined8 local_458;
  undefined8 local_450;
  ulonglong auStack_448 [2];
  wchar_t *pwStack_438;
  undefined1 *local_430;
  int local_418 [2];
  longlong local_410;
  char *local_408;
  undefined8 local_400;
  int *local_3f8;
  longlong *local_3f0;
  longlong *plStack_3e8;
  undefined8 *****local_3e0;
  longlong lStack_3d8;
  uint local_3d0;
  undefined8 uStack_3cc;
  undefined4 uStack_3c4;
  longlong local_3c0;
  undefined8 uStack_3b8;
  wchar_t *local_3a8;
  undefined8 *****local_3a0;
  wchar_t *local_398;
  undefined1 *local_390;
  undefined4 local_378 [2];
  undefined8 local_370;
  undefined8 uStack_368;
  undefined8 local_360;
  undefined8 local_358;
  undefined1 local_350 [16];
  undefined1 local_340 [232];
  wchar_t *local_258;
  undefined8 local_250;
  undefined4 *local_248;
  undefined4 local_238;
  undefined8 local_234;
  undefined8 uStack_22c;
  int local_224;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  ulonglong local_214;
  undefined8 uStack_20c;
  undefined8 local_204;
  undefined8 uStack_1fc;
  undefined4 local_1f4;
  undefined4 uStack_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined8 local_1e4;
  undefined8 uStack_1dc;
  undefined4 local_1d4;
  undefined8 *****local_1c8;
  longlong lStack_1c0;
  longlong local_1b8;
  ulonglong local_1b0;
  uint local_1a8;
  uint local_1a4;
  uint local_1a0 [2];
  undefined8 *****local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  ulonglong local_180;
  undefined4 local_178 [2];
  ulonglong local_170;
  longlong lStack_168;
  longlong local_160;
  ulonglong local_158;
  longlong lStack_150;
  longlong local_148;
  undefined8 *****local_140;
  undefined8 uStack_138;
  longlong local_130;
  ulonglong local_128;
  undefined8 *****local_120 [2];
  undefined4 local_110;
  undefined4 uStack_10c;
  ulonglong local_108;
  undefined4 local_100;
  undefined4 local_fc;
  undefined8 local_f8;
  undefined8 uStack_f0;
  longlong local_e8;
  longlong lStack_e0;
  undefined1 local_d8 [96];
  undefined8 *****local_78 [2];
  undefined8 local_68;
  ulonglong local_60;
  ulonglong local_48;

  local_48 = DAT_180496b80 ^ (ulonglong)auStack_4b8;
  local_478[0] = 1;
  local_468 = L"Stove::PcClientModule::WinHttpTransport::Execute";
  local_460 = 0x30;
  local_3f8 = param_3;
  local_248 = param_2;
  FUN_180011fc0(local_d8,&local_468,6);
  FUN_180004940(param_2);
  puVar22 = auStack_4b8;
  local_478[0] = 1;
  if ((*(longlong *)(param_1 + 0x100) != 0) && (**(char **)(param_1 + 0x100) != '\0')) {
    *(undefined1 *)(param_2 + 0x12) = 1;
    goto LAB_18001675d;
  }
  lVar10 = FUN_180003820();
  iVar9 = *(int *)(lVar10 + 0x4c);
  if (iVar9 != 0) {
    local_1c8 = (undefined8 *****)0x0;
    lStack_1c0 = 0;
    local_1b8 = 0;
    local_1b0 = 0;
    uVar28 = FUN_180007360(&local_1c8,"Injected failure (test).",0x18);
    uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,iVar9);
    FUN_180272420(param_2 + 0xe,uVar11);
    FUN_180271d00(auStack_448 + 2);
    FUN_1800079e0(&local_1c8);
    puVar22 = auStack_4b8;
    goto LAB_18001675d;
  }
  if (*(longlong *)(param_1 + 8) == 0) {
    FUN_1800152a0(param_1);
  }
  if (*(longlong *)(param_1 + 8) == 0) {
    DVar8 = GetLastError();
    local_1c8 = (undefined8 *****)0x0;
    lStack_1c0 = 0;
    local_1b8 = 0;
    local_1b0 = 0;
    uVar28 = FUN_180007360(&local_1c8,"WinHttpOpen failed.",0x13);
    uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
    FUN_180272420(param_2 + 0xe,uVar11);
    FUN_180271d00(auStack_448 + 2);
    FUN_1800079e0(&local_1c8);
    puVar22 = auStack_4b8;
    goto LAB_18001675d;
  }
  if (0 < *(longlong *)(param_3 + 0x16)) {
    local_498._0_4_ = (int)*(longlong *)(param_3 + 0x16) * 1000;
    WinHttpSetTimeouts(*(longlong *)(param_1 + 8),*(int *)(param_1 + 200) * 1000,
                       *(int *)(param_1 + 0xcc) * 1000);
  }
  FUN_180201760(local_120,param_3 + 2,0xfde9);
  puVar21 = auStack_4b8;
  local_478[0] = 3;
  local_234 = 0;
  uStack_22c = 0;
  local_224 = 0;
  uStack_220 = 0;
  uStack_21c = 0;
  uStack_218 = 0;
  local_214 = 0;
  uStack_20c = 0;
  local_204 = 0;
  uStack_1fc = 0;
  local_1f4 = 0;
  uStack_1f0 = 0;
  uStack_1ec = 0;
  uStack_1e8 = 0;
  local_1e4 = 0;
  uStack_1dc = 0;
  local_1d4 = 0;
  local_238 = 0x68;
  uVar27 = CONCAT44(uStack_10c,local_110);
  if (uVar27 < 0x10001) {
    uVar26 = 0x200;
    if (0x200 < uVar27 + 1) {
      uVar26 = uVar27 + 1;
    }
    pcVar24 = (char *)(uVar27 * 2 | 1);
    local_408 = (char *)0x1000;
    if ((char *)0x1000 < pcVar24) {
      local_408 = pcVar24;
    }
    local_170 = 0;
    lStack_168 = 0;
    local_160 = 0;
    puVar22 = auStack_4b8;
    if (uVar26 != 0) {
      if (0x7fffffffffffffff < uVar26) {
                    /* WARNING: Subroutine does not return */
        FUN_18001ae50();
      }
      uVar26 = uVar26 * 2;
      if (uVar26 == 0) {
        local_170 = 0;
      }
      else if (uVar26 < 0x1000) {
        local_170 = FUN_18027a7c0(uVar26);
        puVar21 = auStack_4b8;
      }
      else {
        if (uVar26 + 0x27 <= uVar26) {
                    /* WARNING: Subroutine does not return */
          FUN_180001a50();
        }
        lVar13 = FUN_18027a7c0();
        puVar21 = auStack_4b8;
        lVar10 = lVar13;
        if (lVar13 == 0) {
          lVar10 = 5;
          pcVar3 = (code *)swi(0x29);
          lVar13 = (*pcVar3)();
          puVar21 = auStack_4b0;
        }
        local_170 = lVar13 + 0x27U & 0xffffffffffffffe0;
        *(longlong *)(local_170 - 8) = lVar10;
      }
      lVar10 = uVar26 + local_170;
      *(undefined8 *)(puVar21 + -8) = 0x180015964;
      local_160 = lVar10;
      FUN_180304a60(local_170,0,uVar26);
      puVar22 = puVar21;
      lStack_168 = lVar10;
    }
    local_158 = 0;
    lStack_150 = 0;
    local_148 = 0;
    if ((char *)0x7fffffffffffffff < local_408) {
                    /* WARNING: Subroutine does not return */
      *(undefined **)(puVar22 + -8) = &UNK_180016bea;
      FUN_18001ae50();
    }
    uVar26 = 0x2000;
    if ((char *)0x1000 < pcVar24) {
      uVar26 = uVar27 * 4 | 2;
    }
    if (uVar26 < 0x1000) {
      *(undefined8 *)(puVar22 + -8) = 0x1800159f1;
      local_158 = FUN_18027a7c0(uVar26);
    }
    else {
      if (uVar26 + 0x27 <= uVar26) {
                    /* WARNING: Subroutine does not return */
        *(undefined **)(puVar22 + -8) = &UNK_180016bf0;
        FUN_180001a50();
      }
      *(undefined8 *)(puVar22 + -8) = 0x1800159cc;
      lVar13 = FUN_18027a7c0();
      lVar10 = lVar13;
      if (lVar13 == 0) {
        lVar10 = 5;
        pcVar3 = (code *)swi(0x29);
        lVar13 = (*pcVar3)();
        puVar22 = puVar22 + 8;
      }
      local_158 = lVar13 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(local_158 - 8) = lVar10;
    }
    lVar10 = uVar26 + local_158;
    *(undefined8 *)(puVar22 + -8) = 0x180015a10;
    local_148 = lVar10;
    FUN_180304a60(local_158,0,uVar26);
    uStack_220 = (undefined4)local_170;
    uStack_21c = (undefined4)(local_170 >> 0x20);
    uStack_218 = (undefined4)((longlong)(lStack_168 - local_170) >> 1);
    uStack_1f0 = (undefined4)local_158;
    uStack_1ec = (undefined4)(local_158 >> 0x20);
    uStack_1e8 = (undefined4)((longlong)(lVar10 - local_158) >> 1);
    pppppuVar18 = local_120;
    if (7 < local_108) {
      pppppuVar18 = local_120[0];
    }
    *(undefined8 *)(puVar22 + -8) = 0x180015a7f;
    lStack_150 = lVar10;
    iVar9 = WinHttpCrackUrl(pppppuVar18,local_110,0,&local_238);
    if (iVar9 == 0) {
      *(undefined8 *)(puVar22 + -8) = 0x180015a89;
      DVar8 = GetLastError();
      local_1c8 = (undefined8 *****)0x0;
      lStack_1c0 = 0;
      local_1b8 = 0;
      local_1b0 = 0;
      *(undefined8 *)(puVar22 + -8) = 0x180015abc;
      uVar28 = FUN_180007360(&local_1c8,"WinHttpCrackUrl failed.",0x17);
      *(undefined8 *)(puVar22 + -8) = 0x180015ad0;
      uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
      *(undefined8 *)(puVar22 + -8) = 0x180015adc;
      FUN_180272420(param_2 + 0xe,uVar11);
      *(undefined8 *)(puVar22 + -8) = 0x180015ae5;
      FUN_180271d00(auStack_448 + 2);
      *(undefined8 *)(puVar22 + -8) = 0x180015af2;
      FUN_1800079e0(&local_1c8);
    }
    else {
      uVar11 = *(undefined8 *)(param_1 + 8);
      *(undefined8 *)(puVar22 + -8) = 0x180015b13;
      lVar10 = WinHttpConnect(uVar11,CONCAT44(uStack_21c,uStack_220),local_214 & 0xffff,0);
      piVar1 = local_3f8;
      local_410 = lVar10;
      if (lVar10 == 0) {
        *(undefined8 *)(puVar22 + -8) = 0x180015b25;
        DVar8 = GetLastError();
        local_1c8 = (undefined8 *****)0x0;
        lStack_1c0 = 0;
        local_1b8 = 0;
        local_1b0 = 0;
        *(undefined8 *)(puVar22 + -8) = 0x180015b58;
        uVar28 = FUN_180007360(&local_1c8,"WinHttpConnect failed.",0x16);
        *(undefined8 *)(puVar22 + -8) = 0x180015b6c;
        uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
        *(undefined8 *)(puVar22 + -8) = 0x180015b78;
        FUN_180272420(param_2 + 0xe,uVar11);
        *(undefined8 *)(puVar22 + -8) = 0x180015b81;
        FUN_180271d00(auStack_448 + 2);
        *(undefined8 *)(puVar22 + -8) = 0x180015b8e;
        FUN_1800079e0(&local_1c8);
      }
      else {
        iVar9 = *local_3f8;
        local_3c0 = lVar10;
        if (iVar9 == 0) {
          pwVar19 = L"GET";
LAB_180015be6:
          uVar11 = 3;
        }
        else {
          if (iVar9 == 1) {
            pwVar19 = L"PUT";
            goto LAB_180015be6;
          }
          if (iVar9 == 2) {
            uVar11 = 4;
            pwVar19 = L"POST";
          }
          else {
            if (iVar9 != 3) {
              *(char **)(puVar22 + 0x50) = "Unknown HTTP method: {}";
              *(undefined8 *)(puVar22 + 0x58) = 0x17;
              *(undefined8 *)(puVar22 + -8) = 0x180016bb5;
              local_418[0] = iVar9;
              uVar11 = FUN_180017750(&local_3e0,puVar22 + 0x50,local_418);
              *(undefined8 *)(puVar22 + -8) = 0x180016bc5;
              FUN_1800109a0(&local_1c8,uVar11);
                    /* WARNING: Subroutine does not return */
              *(undefined8 *)(puVar22 + -8) = 0x180016bd8;
              FUN_18027d720(&local_1c8,&DAT_1804901f8);
            }
            uVar11 = 6;
            pwVar19 = L"DELETE";
          }
        }
        local_198 = (undefined8 *****)0x0;
        uStack_190 = 0;
        local_188 = 0;
        local_180 = 0;
        *(undefined8 *)(puVar22 + -8) = 0x180015c10;
        FUN_180019460(&local_198,pwVar19,uVar11);
        uVar25 = 0x803;
        *(undefined4 *)(puVar22 + 0x40) = 0x803;
        pppppuVar18 = &local_198;
        if (7 < local_180) {
          pppppuVar18 = local_198;
        }
        uVar28 = 0;
        if (local_224 == 2) {
          uVar28 = 0x800000;
        }
        *(undefined4 *)(puVar22 + 0x30) = uVar28;
        *(undefined8 *)(puVar22 + 0x28) = 0;
        *(undefined8 *)(puVar22 + 0x20) = 0;
        *(undefined8 *)(puVar22 + -8) = 0x180015c64;
        piVar14 = (int *)WinHttpOpenRequest(lVar10,pppppuVar18,CONCAT44(uStack_1ec,uStack_1f0),0);
        local_3f8 = piVar14;
        if (piVar14 == (int *)0x0) {
          *(undefined8 *)(puVar22 + -8) = 0x180015c76;
          DVar8 = GetLastError();
          local_1c8 = (undefined8 *****)0x0;
          lStack_1c0 = 0;
          local_1b8 = 0;
          local_1b0 = 0;
          *(undefined8 *)(puVar22 + -8) = 0x180015ca9;
          uVar28 = FUN_180007360(&local_1c8,"WinHttpOpenRequest failed.",0x1a);
          *(undefined8 *)(puVar22 + -8) = 0x180015cbd;
          uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
          *(undefined8 *)(puVar22 + -8) = 0x180015cc9;
          FUN_180272420(param_2 + 0xe,uVar11);
          *(undefined8 *)(puVar22 + -8) = 0x180015cd2;
          FUN_180271d00(auStack_448 + 2);
          *(undefined8 *)(puVar22 + -8) = 0x180015cdf;
          FUN_1800079e0(&local_1c8);
        }
        else {
          local_3f0 = (longlong *)0x0;
          plStack_3e8 = (longlong *)0x0;
          *(undefined8 *)(puVar22 + -8) = 0x180015cf8;
          FUN_1800116d0(param_1 + 0x60,&local_3f0);
          plVar23 = local_3f0;
          LOCK();
          lVar10 = local_3f0[1];
          *(char *)(local_3f0 + 1) = '\x01';
          UNLOCK();
          if (((char)lVar10 == '\0') && (lVar10 = *local_3f0, *local_3f0 = 0, lVar10 != 0)) {
            *(undefined8 *)(puVar22 + -8) = 0x180015d1a;
            WinHttpCloseHandle();
          }
          *plVar23 = (longlong)piVar14;
          LOCK();
          *(undefined1 *)(plVar23 + 1) = 0;
          UNLOCK();
          *(undefined8 *)(puVar22 + -8) = 0x180015d27;
          lVar10 = FUN_180003820();
          if (*(char *)(lVar10 + 0x48) == '\0') {
            if (DAT_1804cded8 == '\0') {
              uStack_368 = 0;
              local_360 = 0;
              local_358 = 7;
              local_370 = 0;
              *(undefined8 *)(puVar22 + -8) = 0x180015d7e;
              FUN_180018420(local_350);
              local_378[0] = 4;
              pppppuVar18 = local_78;
              if (7 < local_60) {
                pppppuVar18 = local_78[0];
              }
              *(undefined8 *)(puVar22 + -8) = 0x180015dad;
              FUN_1800197c0(&local_370,pppppuVar18,local_68);
              local_1c8 = (undefined8 *****)0x0;
              lStack_1c0 = 0;
              local_1b8 = 0;
              local_1b0 = 0;
              *(undefined8 *)(puVar22 + -8) = 0x180015ddf;
              FUN_180019460(&local_1c8,
                            L"[Restful] Proxy delegated to session AUTOMATIC_PROXY (request proxy untouched)"
                            ,0x4e);
              pppppuVar18 = &local_1c8;
              if (7 < local_1b0) {
                pppppuVar18 = local_1c8;
              }
              *(undefined8 *)(puVar22 + -8) = 0x180015e07;
              FUN_180019900(local_340,pppppuVar18,local_1b8);
              *(undefined8 *)(puVar22 + -8) = 0x180015e14;
              FUN_180007970(&local_1c8);
              *(undefined8 *)(puVar22 + -8) = 0x180015e1e;
              FUN_180012f10(local_378);
              DAT_1804cded8 = '\x01';
            }
          }
          else if (*(longlong *)(param_1 + 0xf8) != 0) {
            *(undefined8 *)(puVar22 + -8) = 0x180015d4c;
            FUN_180014720(piVar14,local_120);
          }
          uStack_138 = 0;
          local_130 = 0;
          local_128 = 7;
          local_140 = (undefined8 *****)0x0;
          plVar23 = (longlong *)**(longlong **)(piVar1 + 10);
          if (*(char *)((longlong)plVar23 + 0x19) == '\0') {
            do {
              *(undefined8 *)(puVar22 + -8) = 0x180015e73;
              FUN_180201760(&local_398,plVar23 + 8,0xfde9);
              *(uint *)(puVar22 + 0x40) = uVar25 | 0x20;
              *(undefined8 *)(puVar22 + -8) = 0x180015e8f;
              FUN_180201760(auStack_448 + 2,plVar23 + 4,0xfde9);
              *(uint *)(puVar22 + 0x40) = uVar25 | 0x220;
              *(undefined8 *)(puVar22 + -8) = 0x180015eb0;
              puVar15 = (undefined4 *)FUN_180019640(auStack_448 + 2,&DAT_1803f8060,1);
              uVar28 = puVar15[1];
              uVar5 = puVar15[2];
              uVar6 = puVar15[3];
              *(undefined4 *)(puVar22 + 0x60) = *puVar15;
              *(undefined4 *)(puVar22 + 100) = uVar28;
              *(undefined4 *)(puVar22 + 0x68) = uVar5;
              *(undefined4 *)(puVar22 + 0x6c) = uVar6;
              uVar11 = *(undefined8 *)(puVar15 + 6);
              *(undefined8 *)(puVar22 + 0x70) = *(undefined8 *)(puVar15 + 4);
              *(undefined8 *)(puVar22 + 0x78) = uVar11;
              *(undefined8 *)(puVar15 + 4) = 0;
              *(undefined8 *)(puVar15 + 6) = 7;
              *(undefined2 *)puVar15 = 0;
              *(uint *)(puVar22 + 0x40) = uVar25 | 800;
              *(undefined8 *)(puVar22 + -8) = 0x180015ef1;
              FUN_180019f80(&local_1c8);
              *(uint *)(puVar22 + 0x40) = uVar25 | 0x3a0;
              *(undefined8 *)(puVar22 + -8) = 0x180015f16;
              plVar16 = (longlong *)FUN_180019640(&local_1c8,&DAT_1803f7d2c,2);
              local_3e0 = (undefined8 *****)*plVar16;
              lStack_3d8 = plVar16[1];
              lVar10 = plVar16[2];
              uVar27 = plVar16[3];
              local_3d0 = (uint)lVar10;
              uStack_3cc._0_4_ = (undefined4)((ulonglong)lVar10 >> 0x20);
              uStack_3cc._4_4_ = (undefined4)uVar27;
              uStack_3c4 = (undefined4)(uVar27 >> 0x20);
              plVar16[2] = 0;
              plVar16[3] = 7;
              *(undefined2 *)plVar16 = 0;
              uVar25 = uVar25 | 0x3e0;
              *(uint *)(puVar22 + 0x40) = uVar25;
              pppppuVar18 = &local_3e0;
              if (7 < uVar27) {
                pppppuVar18 = local_3e0;
              }
              *(undefined8 *)(puVar22 + -8) = 0x180015f6c;
              FUN_180019640(&local_140,pppppuVar18,lVar10);
              *(undefined8 *)(puVar22 + -8) = 0x180015f76;
              FUN_180007970(&local_3e0);
              *(undefined8 *)(puVar22 + -8) = 0x180015f83;
              FUN_180007970(&local_1c8);
              *(undefined8 *)(puVar22 + -8) = 0x180015f8e;
              FUN_180007970(puVar22 + 0x60);
              *(undefined8 *)(puVar22 + -8) = 0x180015f98;
              FUN_180007970(auStack_448 + 2);
              *(undefined8 *)(puVar22 + -8) = 0x180015fa2;
              FUN_180007970(&local_398);
              plVar16 = (longlong *)plVar23[2];
              if (*(char *)((longlong)plVar16 + 0x19) == '\0') {
                cVar2 = *(char *)(*plVar16 + 0x19);
                plVar23 = plVar16;
                while (cVar2 == '\0') {
                  plVar23 = (longlong *)*plVar23;
                  cVar2 = *(char *)(*plVar23 + 0x19);
                }
              }
              else {
                cVar2 = *(char *)(plVar23[1] + 0x19);
                plVar7 = (longlong *)plVar23[1];
                plVar16 = plVar23;
                while ((plVar23 = plVar7, cVar2 == '\0' && (plVar16 == (longlong *)plVar23[2]))) {
                  cVar2 = *(char *)(plVar23[1] + 0x19);
                  plVar7 = (longlong *)plVar23[1];
                  plVar16 = plVar23;
                }
              }
            } while (*(char *)((longlong)plVar23 + 0x19) == '\0');
            if (local_130 == 0) goto LAB_180016031;
            *(undefined8 *)(puVar22 + -8) = 0x18001600e;
            FUN_180017f90(&local_140,0);
            if (local_130 == 0) goto LAB_180016031;
            pppppuVar18 = &local_140;
            if (7 < local_128) {
              pppppuVar18 = local_140;
            }
          }
          else {
LAB_180016031:
            pppppuVar18 = (undefined8 *****)0x0;
          }
          piVar14 = local_3f8;
          iVar9 = piVar1[0x12];
          if (*(longlong *)(piVar1 + 0x12) == 0) {
            plVar23 = (longlong *)0x0;
          }
          else {
            plVar23 = (longlong *)(piVar1 + 0xe);
            if (0xf < *(ulonglong *)(piVar1 + 0x14)) {
              plVar23 = (longlong *)*plVar23;
            }
          }
          *(undefined4 *)
           (*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 0x138)
               = 0;
          *(undefined8 *)(puVar22 + 0x30) = 0;
          *(int *)(puVar22 + 0x28) = iVar9;
          *(int *)(puVar22 + 0x20) = iVar9;
          *(undefined8 *)(puVar22 + -8) = 0x180016095;
          iVar9 = WinHttpSendRequest(local_3f8,pppppuVar18,0xffffffff,plVar23);
          if (iVar9 == 0) {
            *(undefined8 *)(puVar22 + -8) = 0x18001609f;
            DVar8 = GetLastError();
            local_1c8 = (undefined8 *****)0x0;
            lStack_1c0 = 0;
            local_1b8 = 0;
            local_1b0 = 0;
            *(undefined8 *)(puVar22 + -8) = 0x1800160d2;
            uVar28 = FUN_180007360(&local_1c8,"WinHttpSendRequest failed.",0x1a);
            *(undefined8 *)(puVar22 + -8) = 0x1800160e6;
            uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
            *(undefined8 *)(puVar22 + -8) = 0x1800160f2;
            FUN_180272420(param_2 + 0xe,uVar11);
            *(undefined8 *)(puVar22 + -8) = 0x1800160fb;
            FUN_180271d00(auStack_448 + 2);
            pppppuVar18 = &local_1c8;
          }
          else {
            *(undefined8 *)(puVar22 + -8) = 0x180016113;
            iVar9 = WinHttpReceiveResponse(piVar14,0);
            if (iVar9 == 0) {
              *(undefined8 *)(puVar22 + -8) = 0x18001611d;
              DVar8 = GetLastError();
              local_1c8 = (undefined8 *****)0x0;
              lStack_1c0 = 0;
              local_1b8 = 0;
              local_1b0 = 0;
              *(undefined8 *)(puVar22 + -8) = 0x180016150;
              uVar28 = FUN_180007360(&local_1c8,"WinHttpReceiveResponse failed.",0x1e);
              *(undefined8 *)(puVar22 + -8) = 0x180016164;
              uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,&local_1c8,DVar8);
              *(undefined8 *)(puVar22 + -8) = 0x180016170;
              FUN_180272420(param_2 + 0xe,uVar11);
              *(undefined8 *)(puVar22 + -8) = 0x180016179;
              FUN_180271d00(auStack_448 + 2);
              pppppuVar18 = &local_1c8;
            }
            else {
              *(undefined8 *)(puVar22 + -8) = 0x180016191;
              FUN_180014ec0(piVar14,param_2);
              local_1a8 = 0;
              local_1a0[0] = 0;
              uStack_f0 = 0;
              local_e8 = 0;
              lStack_e0 = 0xf;
              local_f8 = (undefined8 ****)0x0;
              local_1a4 = 0;
              local_100 = 4;
              *(undefined8 *)(puVar22 + 0x28) = 0;
              *(undefined4 **)(puVar22 + 0x20) = &local_100;
              *(undefined8 *)(puVar22 + -8) = 0x1800161f9;
              local_418[0] = WinHttpQueryHeaders(piVar14,0x20000005,0,&local_1a4);
              if (local_418[0] != 0) {
                uStack_368 = 0;
                local_360 = 0;
                local_358 = 7;
                local_370 = 0;
                *(undefined8 *)(puVar22 + -8) = 0x18001622e;
                FUN_180018420(local_350);
                local_378[0] = 4;
                pppppuVar18 = local_78;
                if (7 < local_60) {
                  pppppuVar18 = local_78[0];
                }
                *(undefined8 *)(puVar22 + -8) = 0x18001625d;
                FUN_1800197c0(&local_370,pppppuVar18,local_68);
                local_400 = CONCAT44(local_400._4_4_,local_1a4);
                local_408 = (char *)0x2000000000000000;
                *(undefined8 *)(puVar22 + 0x50) = 1;
                *(char ***)(puVar22 + 0x58) = &local_408;
                local_3a8 = L"Expected Content-Length: {}";
                local_3a0 = (undefined8 *****)0x1b;
                *(undefined8 *)(puVar22 + -8) = 0x1800162ac;
                FUN_180019bf0(&local_1c8,&local_3a8,puVar22 + 0x50);
                uVar25 = uVar25 | 0x1000;
                *(uint *)(puVar22 + 0x40) = uVar25;
                pppppuVar18 = &local_1c8;
                if (7 < local_1b0) {
                  pppppuVar18 = local_1c8;
                }
                *(undefined8 *)(puVar22 + -8) = 0x1800162dd;
                FUN_180019900(local_340,pppppuVar18,local_1b8);
                *(undefined8 *)(puVar22 + -8) = 0x1800162ea;
                FUN_180007970(&local_1c8);
                *(undefined8 *)(puVar22 + -8) = 0x1800162f4;
                FUN_180012f10(local_378);
                *(undefined8 *)(puVar22 + -8) = 0x180016306;
                FUN_180006440(&local_f8,local_1a4);
              }
              pcVar24 = (char *)0x0;
              local_408 = (char *)0x0;
              local_1a8 = 0;
              *(undefined8 *)(puVar22 + -8) = 0x180016323;
              iVar9 = WinHttpQueryDataAvailable(piVar14,&local_1a8);
              while (iVar9 != 0) {
                if (local_1a8 == 0) {
                  if (local_418[0] == 0) {
                    uStack_368 = 0;
                    local_360 = 0;
                    local_358 = 7;
                    local_370 = 0;
                    *(undefined8 *)(puVar22 + -8) = 0x1800169aa;
                    FUN_180018420(local_350);
                    local_378[0] = 4;
                    pppppuVar18 = local_78;
                    if (7 < local_60) {
                      pppppuVar18 = local_78[0];
                    }
                    *(undefined8 *)(puVar22 + -8) = 0x1800169d9;
                    FUN_1800197c0(&local_370,pppppuVar18,local_68);
                    *(undefined8 *)(puVar22 + 0x50) = 0;
                    *(char **)(puVar22 + 0x58) = pcVar24;
                    *(undefined8 *)(puVar22 + 0x50) = 0x4000000000000000;
                    pwStack_438 = (wchar_t *)0x1;
                    local_430 = puVar22 + 0x50;
                    local_398 = L"Response read complete (no Content-Length header): {} bytes";
                    local_390 = (undefined1 *)0x3b;
                    *(undefined8 *)(puVar22 + -8) = 0x180016a22;
                    FUN_180019bf0(puVar22 + 0x60,&local_398,auStack_448 + 2);
                    *(uint *)(puVar22 + 0x40) = uVar25 | 0x2000;
                    puVar20 = puVar22 + 0x60;
                    if (7 < *(ulonglong *)(puVar22 + 0x78)) {
                      puVar20 = *(undefined1 **)(puVar22 + 0x60);
                    }
                    *(undefined8 *)(puVar22 + -8) = 0x180016a4b;
                    FUN_180019900(local_340,puVar20,*(undefined8 *)(puVar22 + 0x70));
                    *(undefined8 *)(puVar22 + -8) = 0x180016a56;
                    FUN_180007970(puVar22 + 0x60);
                  }
                  else if (pcVar24 == (char *)(ulonglong)local_1a4) {
                    uStack_368 = 0;
                    local_360 = 0;
                    local_358 = 7;
                    local_370 = 0;
                    *(undefined8 *)(puVar22 + -8) = 0x1800168ec;
                    FUN_180018420(local_350);
                    local_378[0] = 4;
                    pppppuVar18 = local_78;
                    if (7 < local_60) {
                      pppppuVar18 = local_78[0];
                    }
                    *(undefined8 *)(puVar22 + -8) = 0x18001691b;
                    FUN_1800197c0(&local_370,pppppuVar18,local_68);
                    *(undefined8 *)(puVar22 + 0x50) = 0;
                    *(char **)(puVar22 + 0x58) = pcVar24;
                    *(undefined8 *)(puVar22 + 0x50) = 0x4000000000000000;
                    pwStack_438 = (wchar_t *)0x1;
                    local_430 = puVar22 + 0x50;
                    local_398 = L"Successfully read complete response: {} bytes";
                    local_390 = (undefined1 *)0x2d;
                    *(undefined8 *)(puVar22 + -8) = 0x180016963;
                    FUN_180019bf0(&local_3e0,&local_398,auStack_448 + 2);
                    *(uint *)(puVar22 + 0x40) = uVar25 | 0x4000;
                    *(undefined8 *)(puVar22 + -8) = 0x18001697a;
                    FUN_1800139a0(local_378,&local_3e0);
                    *(undefined8 *)(puVar22 + -8) = 0x180016984;
                    FUN_180007970(&local_3e0);
                  }
                  else {
                    *(undefined8 *)(puVar22 + -8) = 0x180016882;
                    uVar11 = FUN_180012e90(local_378,3,local_78);
                    pwStack_438 = L"Content-Length mismatch! Expected: {}, Actual: {}";
                    local_430 = (undefined1 *)0x31;
                    *(undefined8 *)(puVar22 + -8) = 0x1800168b0;
                    uVar17 = FUN_1800177b0(&local_3e0,auStack_448 + 2,&local_1a4,&local_408);
                    *(undefined8 *)(puVar22 + -8) = 0x1800168bc;
                    FUN_1800139a0(uVar11,uVar17);
                    *(undefined8 *)(puVar22 + -8) = 0x1800168c6;
                    FUN_180007970(&local_3e0);
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x180016a60;
                  FUN_180012f10(local_378);
                  plVar23 = (longlong *)(param_2 + 2);
                  if (plVar23 != &local_f8) {
                    if (0xf < *(ulonglong *)(param_2 + 8)) {
                      lVar10 = *plVar23;
                      if (*(ulonglong *)(param_2 + 8) + 1 < 0x1000) goto LAB_180016aa8;
                      lVar13 = *(longlong *)(lVar10 + -8);
                      if (0x1f < (lVar10 - lVar13) - 8U) goto LAB_180016aa1;
LAB_180016aab:
                      *(undefined8 *)(puVar22 + -8) = 0x180016ab3;
                      FUN_18027ac90(lVar13);
                    }
                    *(undefined4 *)plVar23 = (undefined4)local_f8;
                    *(undefined4 *)((longlong)plVar23 + 4) = local_f8._4_4_;
                    *(undefined4 *)(plVar23 + 1) = (undefined4)uStack_f0;
                    *(undefined4 *)((longlong)plVar23 + 0xc) = uStack_f0._4_4_;
                    plVar23[2] = local_e8;
                    plVar23[3] = lStack_e0;
                    local_e8 = 0;
                    lStack_e0 = 0xf;
                    local_f8 = (undefined8 ****)((ulonglong)local_f8 & 0xffffffffffffff00);
                  }
                  local_178[0] = 0;
                  local_fc = 4;
                  *(undefined8 *)(puVar22 + 0x28) = 0;
                  *(undefined4 **)(puVar22 + 0x20) = &local_fc;
                  *(undefined8 *)(puVar22 + -8) = 0x180016b1a;
                  iVar9 = WinHttpQueryHeaders(piVar14,0x20000013,0,local_178);
                  if (iVar9 == 0) {
                    *(undefined8 *)(puVar22 + -8) = 0x180016b24;
                    DVar8 = GetLastError();
                    *(undefined8 *)(puVar22 + 0x60) = 0;
                    *(undefined8 *)(puVar22 + 0x68) = 0;
                    *(undefined8 *)(puVar22 + 0x70) = 0;
                    *(undefined8 *)(puVar22 + 0x78) = 0;
                    *(undefined8 *)(puVar22 + -8) = 0x180016b4f;
                    uVar28 = FUN_180007360(puVar22 + 0x60,"WinHttpQueryHeaders failed.",0x1b);
                    *(undefined8 *)(puVar22 + -8) = 0x180016b61;
                    uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,puVar22 + 0x60,DVar8);
                    *(undefined8 *)(puVar22 + -8) = 0x180016b6d;
                    FUN_180272420(param_2 + 0xe,uVar11);
                    *(undefined8 *)(puVar22 + -8) = 0x180016b76;
                    FUN_180271d00(auStack_448 + 2);
                    goto LAB_1800166c3;
                  }
                  *param_2 = local_178[0];
                  goto LAB_1800166ce;
                }
                uVar27 = (ulonglong)local_1a8;
                if (0x100000 < local_1a8) {
                  uVar27 = 0x100000;
                }
                local_1c8 = (undefined8 *****)0x0;
                lStack_1c0 = 0;
                local_1b8 = 0;
                if ((int)uVar27 != 0) {
                  *(undefined8 *)(puVar22 + -8) = 0x18001637d;
                  FUN_18001a9d0(&local_1c8,uVar27);
                  pppppuVar18 = local_1c8;
                  *(undefined8 *)(puVar22 + -8) = 0x180016391;
                  FUN_180304a60(local_1c8,0,uVar27);
                  lStack_1c0 = (longlong)pppppuVar18 + uVar27;
                  piVar14 = local_3f8;
                }
                plVar23 = (longlong *)0x4000000000000000;
                *(undefined8 *)(puVar22 + -8) = 0x1800163c4;
                iVar9 = WinHttpReadData(piVar14,local_1c8,uVar27,local_1a0);
                if (iVar9 == 0) {
                  *(undefined8 *)(puVar22 + -8) = 0x18001679c;
                  DVar8 = GetLastError();
                  plVar23 = (longlong *)(ulonglong)DVar8;
                  *(undefined8 *)(puVar22 + 0x60) = 0;
                  *(undefined8 *)(puVar22 + 0x68) = 0;
                  *(undefined8 *)(puVar22 + 0x70) = 0;
                  *(undefined8 *)(puVar22 + 0x78) = 0;
                  *(undefined8 *)(puVar22 + -8) = 0x1800167c8;
                  uVar28 = FUN_180007360(puVar22 + 0x60,"WinHttpReadData failed.",0x17);
                  *(undefined8 *)(puVar22 + -8) = 0x1800167da;
                  uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,puVar22 + 0x60,DVar8);
                  *(undefined8 *)(puVar22 + -8) = 0x1800167e6;
                  FUN_180272420(param_2 + 0xe,uVar11);
                  *(undefined8 *)(puVar22 + -8) = 0x1800167ef;
                  FUN_180271d00(auStack_448 + 2);
                  *(undefined8 *)(puVar22 + -8) = 0x1800167fa;
                  FUN_1800079e0(puVar22 + 0x60);
                  if (local_1c8 != (undefined8 *****)0x0) {
                    uVar27 = local_1b8 - (longlong)local_1c8;
                    if (uVar27 < 0x1000) {
                      pppppuVar18 = local_1c8;
                    }
                    else {
                      if (0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)local_1c8[-1])))
                      {
LAB_180016aa1:
                        pcVar3 = (code *)swi(0x29);
                        lVar10 = (*pcVar3)(5);
                        puVar22 = puVar22 + 8;
LAB_180016aa8:
                        lVar13 = lVar10;
                        goto LAB_180016aab;
                      }
                      uVar27 = uVar27 + 0x27;
                      pppppuVar18 = (undefined8 *****)local_1c8[-1];
                    }
                    *(undefined8 *)(puVar22 + -8) = 0x180016841;
                    FUN_18027ac90(pppppuVar18,uVar27);
                    local_1c8 = (undefined8 *****)0x0;
                    lStack_1c0 = 0;
                    local_1b8 = 0;
                  }
                  goto LAB_1800166ce;
                }
                if (local_1a0[0] != 0) {
                  *(undefined8 *)(puVar22 + -8) = 0x1800163f0;
                  FUN_1800076e0(&local_f8,local_1c8,local_1a0[0]);
                  pcVar24 = pcVar24 + local_1a0[0];
                  uStack_368 = 0;
                  local_360 = 0;
                  local_358 = 7;
                  local_370 = 0;
                  *(undefined8 *)(puVar22 + -8) = 0x18001641d;
                  local_408 = pcVar24;
                  FUN_180018420(local_350);
                  local_378[0] = 6;
                  pppppuVar18 = local_78;
                  if (7 < local_60) {
                    pppppuVar18 = local_78[0];
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x18001644c;
                  FUN_1800197c0(&local_370,pppppuVar18,local_68);
                  local_3d0 = local_1a0[0];
                  local_3e0 = (undefined8 *****)0x2000000000000000;
                  lStack_3d8 = 0x4000000000000004;
                  local_3a8 = (wchar_t *)0x2;
                  local_3a0 = &local_3e0;
                  local_258 = L"Read chunk: {} bytes, Total: {} bytes";
                  local_250 = 0x25;
                  *(undefined8 *)(puVar22 + -8) = 0x1800164b4;
                  uStack_3cc = pcVar24;
                  FUN_180019bf0(puVar22 + 0x60,&local_258,&local_3a8);
                  uVar25 = uVar25 | 0x10;
                  *(uint *)(puVar22 + 0x40) = uVar25;
                  puVar20 = puVar22 + 0x60;
                  if (7 < *(ulonglong *)(puVar22 + 0x78)) {
                    puVar20 = *(undefined1 **)(puVar22 + 0x60);
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x1800164dc;
                  FUN_180019900(local_340,puVar20,*(undefined8 *)(puVar22 + 0x70));
                  *(undefined8 *)(puVar22 + -8) = 0x1800164e7;
                  FUN_180007970(puVar22 + 0x60);
                  *(undefined8 *)(puVar22 + -8) = 0x1800164f1;
                  FUN_180012f10(local_378);
                }
                if ((pcVar24 != (char *)0x0) &&
                   (auVar4._8_8_ = 0, auVar4._0_8_ = pcVar24,
                   lVar10 = SUB168(ZEXT816(0x47ae147ae147ae15) * auVar4,8),
                   pcVar24 ==
                   (char *)((((ulonglong)((longlong)pcVar24 - lVar10) >> 1) + lVar10 >> 0x10) *
                           0x19000))) {
                  uStack_368 = 0;
                  local_360 = 0;
                  local_358 = 7;
                  local_370 = 0;
                  *(undefined8 *)(puVar22 + -8) = 0x180016547;
                  FUN_180018420(local_350);
                  local_378[0] = 4;
                  pppppuVar18 = local_78;
                  if (7 < local_60) {
                    pppppuVar18 = local_78[0];
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x180016576;
                  FUN_1800197c0(&local_370,pppppuVar18,local_68);
                  *(undefined8 *)(puVar22 + 0x50) = 0;
                  *(ulonglong *)(puVar22 + 0x58) = (ulonglong)pcVar24 >> 10;
                  *(undefined8 *)(puVar22 + 0x50) = 0x4000000000000000;
                  local_398 = (wchar_t *)0x1;
                  local_390 = puVar22 + 0x50;
                  pwStack_438 = L"Downloaded {} KB so far...";
                  local_430 = (undefined1 *)0x1a;
                  *(undefined8 *)(puVar22 + -8) = 0x1800165c6;
                  FUN_180019bf0(puVar22 + 0x60,auStack_448 + 2,&local_398);
                  uVar25 = uVar25 | 0x400;
                  *(uint *)(puVar22 + 0x40) = uVar25;
                  puVar20 = puVar22 + 0x60;
                  if (7 < *(ulonglong *)(puVar22 + 0x78)) {
                    puVar20 = *(undefined1 **)(puVar22 + 0x60);
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x1800165ef;
                  FUN_180019900(local_340,puVar20,*(undefined8 *)(puVar22 + 0x70));
                  *(undefined8 *)(puVar22 + -8) = 0x1800165fa;
                  FUN_180007970(puVar22 + 0x60);
                  *(undefined8 *)(puVar22 + -8) = 0x180016604;
                  FUN_180012f10(local_378);
                }
                if (local_1c8 != (undefined8 *****)0x0) {
                  uVar27 = local_1b8 - (longlong)local_1c8;
                  if (uVar27 < 0x1000) {
                    pppppuVar18 = local_1c8;
                  }
                  else {
                    if (0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)local_1c8[-1])))
                    goto LAB_180016aa1;
                    uVar27 = uVar27 + 0x27;
                    pppppuVar18 = (undefined8 *****)local_1c8[-1];
                  }
                  *(undefined8 *)(puVar22 + -8) = 0x180016647;
                  FUN_18027ac90(pppppuVar18,uVar27);
                }
                local_1a8 = 0;
                *(undefined8 *)(puVar22 + -8) = 0x18001665d;
                iVar9 = WinHttpQueryDataAvailable(piVar14,&local_1a8);
              }
              *(undefined8 *)(puVar22 + -8) = 0x180016670;
              DVar8 = GetLastError();
              *(undefined8 *)(puVar22 + 0x60) = 0;
              *(undefined8 *)(puVar22 + 0x68) = 0;
              *(undefined8 *)(puVar22 + 0x70) = 0;
              *(undefined8 *)(puVar22 + 0x78) = 0;
              *(undefined8 *)(puVar22 + -8) = 0x18001669b;
              uVar28 = FUN_180007360(puVar22 + 0x60,"WinHttpQueryDataAvailable failed.",0x21);
              *(undefined8 *)(puVar22 + -8) = 0x1800166ad;
              uVar11 = FUN_180016c00(uVar28,auStack_448 + 2,puVar22 + 0x60,DVar8);
              *(undefined8 *)(puVar22 + -8) = 0x1800166b9;
              FUN_180272420(param_2 + 0xe,uVar11);
              *(undefined8 *)(puVar22 + -8) = 0x1800166c2;
              FUN_180271d00(auStack_448 + 2);
LAB_1800166c3:
              *(undefined8 *)(puVar22 + -8) = 0x1800166cd;
              FUN_1800079e0(puVar22 + 0x60);
LAB_1800166ce:
              pppppuVar18 = (undefined8 *****)&local_f8;
            }
          }
          *(undefined8 *)(puVar22 + -8) = 0x1800166da;
          FUN_1800079e0(pppppuVar18);
          *(undefined8 *)(puVar22 + -8) = 0x1800166e7;
          FUN_180007970(&local_140);
          plVar23 = plStack_3e8;
          if (plStack_3e8 != (longlong *)0x0) {
            LOCK();
            plVar16 = plStack_3e8 + 1;
            lVar10 = *plVar16;
            *(int *)plVar16 = (int)*plVar16 + -1;
            UNLOCK();
            if ((int)lVar10 == 1) {
              pcVar3 = *(code **)*plStack_3e8;
              *(undefined8 *)(puVar22 + -8) = 0x18001670a;
              (*pcVar3)(plStack_3e8);
              LOCK();
              piVar1 = (int *)((longlong)plVar23 + 0xc);
              iVar9 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar9 == 1) {
                pcVar3 = *(code **)(*plVar23 + 8);
                *(undefined8 *)(puVar22 + -8) = 0x18001671d;
                (*pcVar3)(plVar23);
              }
            }
          }
        }
        *(undefined8 *)(puVar22 + -8) = 0x18001672a;
        FUN_180007970(&local_198);
        *(undefined8 *)(puVar22 + -8) = 0x180016735;
        WinHttpCloseHandle(local_410);
      }
    }
    *(undefined8 *)(puVar22 + -8) = 0x180016742;
    FUN_180019f10(&local_158);
    *(undefined8 *)(puVar22 + -8) = 0x18001674f;
    FUN_180019f10(&local_170);
  }
  else {
    local_458 = 0x4000000000000000;
    auStack_448[1] = 0x10000;
    local_450 = 0x4000000000000008;
    local_468 = (wchar_t *)0x2;
    local_460 = (ulonglong)&local_458;
    local_408 = "URL too long: {} characters (max: {})";
    local_400 = 0x25;
    FUN_1800074e0(&local_3e0,&local_408,&local_468);
    puVar12 = (undefined8 *)FUN_180001bc0(&local_1c8,&local_3e0);
    local_3c0 = 0;
    uStack_3b8 = 0;
    FUN_180245980(&local_3c0);
    FUN_1802724f0(&local_3c0,puVar12,&DAT_180490148);
    *puVar12 = std::exception::vftable;
    FUN_18027c3b0(puVar12 + 1);
    FUN_180272420(param_2 + 0xe,&local_3c0);
    FUN_180271d00(&local_3c0);
    FUN_1800079e0(&local_3e0);
    puVar22 = auStack_4b8;
  }
  *(undefined8 *)(puVar22 + -8) = 0x18001675c;
  FUN_180007970(local_120);
LAB_18001675d:
  *(undefined8 *)(puVar22 + -8) = 0x180016769;
  FUN_1800122a0(local_d8);
  *(undefined8 *)(puVar22 + -8) = 0x18001677b;
  return param_2;
}


```

## FUN_1802085d0 @ 1802085d0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong *
FUN_1802085d0(ulonglong *param_1,PUCHAR param_2,undefined8 param_3,PUCHAR param_4,ULONG param_5,
             longlong param_6,ULONG param_7,PUCHAR param_8,ULONG param_9)

{
  code *pcVar1;
  ULONG cbOutput;
  PUCHAR pUVar2;
  NTSTATUS NVar3;
  longlong lVar4;
  PUCHAR pUVar5;
  ulonglong uVar6;
  PUCHAR pUVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  UCHAR *pbIV;
  undefined8 uStackY_110;
  undefined1 auStackY_108 [8];
  undefined1 auStackY_100 [24];
  BCRYPT_ALG_HANDLE local_a8;
  ULONG local_a0;
  ULONG local_9c;
  BCRYPT_KEY_HANDLE local_98;
  PUCHAR local_90;
  PUCHAR pUStack_88;
  PUCHAR local_80;
  ULONG local_78 [2];
  PUCHAR local_70;
  undefined8 uStack_68;
  longlong local_60;
  ULONG local_58 [2];
  UCHAR local_50 [16];
  ulonglong local_40;

  local_40 = DAT_180496b80 ^ (ulonglong)auStackY_108;
  local_70 = (PUCHAR)0x0;
  uStack_68 = 0;
  local_60 = 0;
  local_a8 = (BCRYPT_HANDLE)0x0;
  local_98 = (BCRYPT_KEY_HANDLE)0x0;
  NVar3 = BCryptOpenAlgorithmProvider(&local_a8,L"AES",(LPCWSTR)0x0,0);
  if ((-1 < NVar3) &&
     (NVar3 = BCryptSetProperty(local_a8,L"ChainingMode",param_2,0x20,0), -1 < NVar3)) {
    local_a0 = 0;
    local_58[0] = 0;
    NVar3 = BCryptGetProperty(local_a8,L"ObjectLength",(PUCHAR)&local_a0,4,local_58,0);
    if (-1 < NVar3) {
      FUN_18020b890(&local_70,local_a0);
      NVar3 = BCryptGenerateSymmetricKey(local_a8,&local_98,local_70,local_a0,param_4,param_5,0);
      if (-1 < NVar3) {
        local_50[0] = '\0';
        local_50[1] = '\0';
        local_50[2] = '\0';
        local_50[3] = '\0';
        local_50[4] = '\0';
        local_50[5] = '\0';
        local_50[6] = '\0';
        local_50[7] = '\0';
        local_50[8] = '\0';
        local_50[9] = '\0';
        local_50[10] = '\0';
        local_50[0xb] = '\0';
        local_50[0xc] = '\0';
        local_50[0xd] = '\0';
        local_50[0xe] = '\0';
        local_50[0xf] = '\0';
        if ((param_6 != 0) && (param_7 != 0)) {
          FUN_1803043b0(local_50,param_6,param_7);
        }
        local_9c = 0;
        pbIV = local_50;
        if (param_6 == 0) {
          pbIV = (PUCHAR)0x0;
        }
        NVar3 = BCryptEncrypt(local_98,param_8,param_9,(void *)0x0,pbIV,param_7,(PUCHAR)0x0,0,
                              &local_9c,1);
        puVar9 = auStackY_108;
        if (NVar3 < 0) {
          *param_1 = 0;
          param_1[1] = 0;
          param_1[2] = 0;
          goto LAB_1802088d6;
        }
        uVar6 = (ulonglong)local_9c;
        pUVar5 = (PUCHAR)(ulonglong)local_9c;
        local_90 = (PUCHAR)0x0;
        pUStack_88 = (PUCHAR)0x0;
        local_80 = (PUCHAR)0x0;
        if (local_9c == 0) {
LAB_1802087e0:
          cbOutput = local_9c;
          if ((param_6 != 0) && (param_7 != 0)) {
            FUN_1803043b0(local_50,param_6,param_7);
          }
          pUVar5 = (PUCHAR)0x0;
          local_78[0] = 0;
          NVar3 = BCryptEncrypt(local_98,param_8,param_9,(void *)0x0,pbIV,param_7,local_90,cbOutput,
                                local_78,1);
          puVar9 = auStackY_108;
          puVar8 = auStackY_108;
          if (-1 < NVar3) {
            FUN_18020b890(&local_90,local_78[0]);
            pUVar2 = local_80;
            pUVar7 = pUStack_88;
            pUVar5 = local_90;
            puVar9 = auStackY_108;
            local_80 = (PUCHAR)0x0;
            pUStack_88 = (PUCHAR)0x0;
            local_90 = (PUCHAR)0x0;
            *param_1 = (ulonglong)pUVar5;
            param_1[1] = (ulonglong)pUVar7;
            param_1[2] = (ulonglong)pUVar2;
            goto LAB_1802088d6;
          }
          *param_1 = 0;
          param_1[1] = 0;
          param_1[2] = 0;
          if (local_90 == (PUCHAR)0x0) goto LAB_1802088d6;
          pUVar7 = local_90;
          if ((ulonglong)((longlong)local_80 - (longlong)local_90) < 0x1000) goto LAB_180208884;
          pUVar7 = *(PUCHAR *)(local_90 + -8);
          puVar9 = auStackY_108;
          if ((PUCHAR)0x1f < local_90 + (-8 - (longlong)pUVar7)) goto LAB_18020887d;
        }
        else {
          if (uVar6 < 0x1000) {
            local_90 = (PUCHAR)FUN_18027a7c0(pUVar5);
LAB_1802087c1:
            pUVar7 = local_90 + uVar6;
            local_80 = pUVar7;
            FUN_180304a60(local_90,0,pUVar5);
            pUStack_88 = pUVar7;
            goto LAB_1802087e0;
          }
          if (uVar6 + 0x27 <= uVar6) {
                    /* WARNING: Subroutine does not return */
            FUN_180001a50();
          }
          lVar4 = FUN_18027a7c0();
          if (lVar4 != 0) {
            local_90 = (PUCHAR)(lVar4 + 0x27U & 0xffffffffffffffe0);
            *(longlong *)(local_90 + -8) = lVar4;
            goto LAB_1802087c1;
          }
LAB_18020887d:
          pcVar1 = (code *)swi(0x29);
          pUVar7 = (PUCHAR)(*pcVar1)(5);
          puVar8 = auStackY_100;
LAB_180208884:
          puVar9 = puVar8;
        }
        *(undefined8 *)(puVar9 + -8) = 0x18020888c;
        FUN_18027ac90(pUVar7);
        local_90 = (PUCHAR)0x0;
        pUStack_88 = (PUCHAR)0x0;
        local_80 = pUVar5;
        goto LAB_1802088d6;
      }
    }
  }
  puVar9 = auStackY_108;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
LAB_1802088d6:
  if (local_98 != (BCRYPT_KEY_HANDLE)0x0) {
    *(undefined8 *)(puVar9 + -8) = 0x1802088e5;
    BCryptDestroyKey(local_98);
  }
  if (local_a8 != (BCRYPT_ALG_HANDLE)0x0) {
    *(undefined8 *)(puVar9 + -8) = 0x1802088f7;
    BCryptCloseAlgorithmProvider(local_a8,0);
  }
  if (local_70 != (PUCHAR)0x0) {
    pUVar5 = local_70;
    if ((0xfff < (ulonglong)(local_60 - (longlong)local_70)) &&
       (pUVar5 = *(PUCHAR *)(local_70 + -8), (PUCHAR)0x1f < local_70 + (-8 - (longlong)pUVar5))) {
      pcVar1 = (code *)swi(0x29);
      pUVar5 = (PUCHAR)(*pcVar1)(5);
      puVar9 = puVar9 + 8;
    }
    *(undefined8 *)(puVar9 + -8) = 0x180208937;
    FUN_18027ac90(pUVar5);
  }
  *(undefined8 *)(puVar9 + -8) = 0x180208946;
  return param_1;
}


```

## FUN_180208fa0 @ 180208fa0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180208fa0(undefined8 *param_1,undefined8 param_2,PUCHAR param_3)

{
  code *pcVar1;
  char cVar2;
  NTSTATUS NVar3;
  PUCHAR pUVar4;
  longlong lVar5;
  longlong lVar6;
  ulonglong uVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  ulonglong uVar10;
  undefined8 uStackY_140;
  undefined1 auStackY_138 [8];
  undefined1 auStackY_130 [24];
  longlong local_c8 [9];
  PUCHAR local_80;
  longlong alStack_78 [2];
  ULONG local_68 [2];
  BCRYPT_KEY_HANDLE local_60;
  BCRYPT_ALG_HANDLE local_58;
  PUCHAR local_50;
  PUCHAR pUStack_48;
  PUCHAR local_40;
  ULONG local_38 [2];
  ulonglong local_30;

  local_30 = DAT_180496b80 ^ (ulonglong)auStackY_138;
  local_c8[0] = 0;
  local_c8[1] = 0;
  local_c8[2] = 0;
  FUN_180207f40(local_c8);
  if (local_c8[0] == local_c8[1]) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
    puVar9 = auStackY_138;
    if (local_c8[0] != 0) {
      uVar7 = local_c8[2] - local_c8[0];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[0];
      }
      else {
        if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[0] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[0] = 0;
      local_c8[1] = 0;
      local_c8[2] = 0;
    }
    FUN_1800079e0(param_2);
    FUN_1800079e0(param_3);
    puVar9 = auStackY_138;
    goto LAB_180209d96;
  }
  local_c8[6] = 0;
  local_c8[7] = 0;
  local_c8[8] = 0;
  local_c8[3] = 0;
  local_c8[4] = 0;
  local_c8[5] = 0;
  cVar2 = FUN_180208c30(local_c8,local_c8 + 6,local_c8 + 3);
  if (cVar2 == '\0') {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
    puVar9 = auStackY_138;
    if (local_c8[3] != 0) {
      uVar7 = local_c8[5] - local_c8[3];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[3];
      }
      else {
        if (0x1f < (local_c8[3] - *(longlong *)(local_c8[3] + -8)) - 8U) {
LAB_180209c93:
          pcVar1 = (code *)swi(0x29);
          lVar5 = (*pcVar1)(5);
          puVar9 = puVar9 + 8;
LAB_180209c9a:
          lVar6 = lVar5;
          goto LAB_180209c9d;
        }
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[3] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[3] = 0;
      local_c8[4] = 0;
      local_c8[5] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[6] != 0) {
      uVar7 = local_c8[8] - local_c8[6];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[6];
      }
      else {
        if (0x1f < (local_c8[6] - *(longlong *)(local_c8[6] + -8)) - 8U) goto LAB_180209cee;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[6] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[6] = 0;
      local_c8[7] = 0;
      local_c8[8] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[0] != 0) {
      uVar7 = local_c8[2] - local_c8[0];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[0];
      }
      else {
        if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[0] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[0] = 0;
      local_c8[1] = 0;
      local_c8[2] = 0;
    }
    FUN_1800079e0(param_2);
    FUN_1800079e0(param_3);
    puVar9 = auStackY_138;
    goto LAB_180209d96;
  }
  local_80 = (PUCHAR)0x0;
  alStack_78[0] = 0;
  alStack_78[1] = 0;
  FUN_180208e40(&local_80,local_c8 + 6,local_c8 + 3);
  local_58 = (BCRYPT_ALG_HANDLE)0x0;
  NVar3 = BCryptOpenAlgorithmProvider(&local_58,L"RSA",(LPCWSTR)0x0,0);
  if (NVar3 < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
    if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
      BCryptCloseAlgorithmProvider(local_58,0);
    }
    puVar9 = auStackY_138;
    if (local_80 != (PUCHAR)0x0) {
      uVar7 = alStack_78[1] - (longlong)local_80;
      if (uVar7 < 0x1000) {
        pUVar4 = local_80;
      }
      else {
        if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)*(PUCHAR *)(local_80 + -8))) {
LAB_180209c38:
          pcVar1 = (code *)swi(0x29);
          lVar5 = (*pcVar1)(5);
          puVar9 = puVar9 + 8;
          goto LAB_180209c3f;
        }
        uVar7 = uVar7 + 0x27;
        pUVar4 = *(PUCHAR *)(local_80 + -8);
      }
      FUN_18027ac90(pUVar4,uVar7);
      local_80 = (PUCHAR)0x0;
      alStack_78[0] = 0;
      alStack_78[1] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[3] != 0) {
      uVar7 = local_c8[5] - local_c8[3];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[3];
      }
      else {
        if (0x1f < (local_c8[3] - *(longlong *)(local_c8[3] + -8)) - 8U) goto LAB_180209c93;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[3] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[3] = 0;
      local_c8[4] = 0;
      local_c8[5] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[6] != 0) {
      uVar7 = local_c8[8] - local_c8[6];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[6];
      }
      else {
        if (0x1f < (local_c8[6] - *(longlong *)(local_c8[6] + -8)) - 8U) goto LAB_180209cee;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[6] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[6] = 0;
      local_c8[7] = 0;
      local_c8[8] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[0] != 0) {
      uVar7 = local_c8[2] - local_c8[0];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[0];
      }
      else {
        if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[0] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[0] = 0;
      local_c8[1] = 0;
      local_c8[2] = 0;
    }
    FUN_1800079e0(param_2);
    FUN_1800079e0(param_3);
    puVar9 = auStackY_138;
    goto LAB_180209d96;
  }
  local_60 = (BCRYPT_KEY_HANDLE)0x0;
  NVar3 = BCryptImportKeyPair(local_58,(BCRYPT_KEY_HANDLE)0x0,L"RSAPUBLICBLOB",&local_60,local_80,
                              (int)alStack_78[0] - (int)local_80,0);
  if (NVar3 < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
    if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
      BCryptDestroyKey(local_60);
    }
    if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
      BCryptCloseAlgorithmProvider(local_58,0);
    }
    puVar9 = auStackY_138;
    if (local_80 != (PUCHAR)0x0) {
      uVar7 = alStack_78[1] - (longlong)local_80;
      if (uVar7 < 0x1000) {
        pUVar4 = local_80;
      }
      else {
        if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)*(PUCHAR *)(local_80 + -8)))
        goto LAB_180209c38;
        uVar7 = uVar7 + 0x27;
        pUVar4 = *(PUCHAR *)(local_80 + -8);
      }
      FUN_18027ac90(pUVar4,uVar7);
      local_80 = (PUCHAR)0x0;
      alStack_78[0] = 0;
      alStack_78[1] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[3] != 0) {
      uVar7 = local_c8[5] - local_c8[3];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[3];
      }
      else {
        if (0x1f < (local_c8[3] - *(longlong *)(local_c8[3] + -8)) - 8U) goto LAB_180209c93;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[3] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[3] = 0;
      local_c8[4] = 0;
      local_c8[5] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[6] != 0) {
      uVar7 = local_c8[8] - local_c8[6];
      if (0xfff < uVar7) {
        if ((local_c8[6] - *(longlong *)(local_c8[6] + -8)) - 8U < 0x20) {
          uVar7 = uVar7 + 0x27;
          lVar5 = *(longlong *)(local_c8[6] + -8);
          goto LAB_1802095aa;
        }
LAB_180209cee:
        pcVar1 = (code *)swi(0x29);
        lVar5 = (*pcVar1)(5);
        puVar9 = puVar9 + 8;
        goto LAB_180209cf5;
      }
      lVar5 = local_c8[6];
LAB_1802095aa:
      FUN_18027ac90(lVar5,uVar7);
      local_c8[6] = 0;
      local_c8[7] = 0;
      local_c8[8] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[0] != 0) {
      uVar7 = local_c8[2] - local_c8[0];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[0];
      }
      else {
        if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[0] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[0] = 0;
      local_c8[1] = 0;
      local_c8[2] = 0;
    }
    FUN_1800079e0(param_2);
    FUN_1800079e0(param_3);
    puVar9 = auStackY_138;
    goto LAB_180209d96;
  }
  local_68[0] = 0;
  pUVar4 = param_3;
  if (0xf < *(ulonglong *)(param_3 + 0x18)) {
    pUVar4 = *(PUCHAR *)param_3;
  }
  NVar3 = BCryptEncrypt(local_60,pUVar4,*(ULONG *)(param_3 + 0x10),(void *)0x0,(PUCHAR)0x0,0,
                        (PUCHAR)0x0,0,local_68,2);
  if (NVar3 < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    FUN_180007360(param_1,&DAT_1803f5d5d,0);
    if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
      BCryptDestroyKey(local_60);
    }
    if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
      BCryptCloseAlgorithmProvider(local_58,0);
    }
    puVar9 = auStackY_138;
    if (local_80 != (PUCHAR)0x0) {
      uVar7 = alStack_78[1] - (longlong)local_80;
      if (uVar7 < 0x1000) {
        pUVar4 = local_80;
      }
      else {
        if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)*(PUCHAR *)(local_80 + -8)))
        goto LAB_180209c38;
        uVar7 = uVar7 + 0x27;
        pUVar4 = *(PUCHAR *)(local_80 + -8);
      }
      FUN_18027ac90(pUVar4,uVar7);
      local_80 = (PUCHAR)0x0;
      alStack_78[0] = 0;
      alStack_78[1] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[3] != 0) {
      uVar7 = local_c8[5] - local_c8[3];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[3];
      }
      else {
        if (0x1f < (local_c8[3] - *(longlong *)(local_c8[3] + -8)) - 8U) goto LAB_180209c93;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[3] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[3] = 0;
      local_c8[4] = 0;
      local_c8[5] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[6] != 0) {
      uVar7 = local_c8[8] - local_c8[6];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[6];
      }
      else {
        if (0x1f < (local_c8[6] - *(longlong *)(local_c8[6] + -8)) - 8U) goto LAB_180209cee;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[6] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[6] = 0;
      local_c8[7] = 0;
      local_c8[8] = 0;
    }
    puVar9 = auStackY_138;
    if (local_c8[0] != 0) {
      uVar7 = local_c8[2] - local_c8[0];
      if (uVar7 < 0x1000) {
        lVar5 = local_c8[0];
      }
      else {
        if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
        uVar7 = uVar7 + 0x27;
        lVar5 = *(longlong *)(local_c8[0] + -8);
      }
      FUN_18027ac90(lVar5,uVar7);
      local_c8[0] = 0;
      local_c8[1] = 0;
      local_c8[2] = 0;
    }
    FUN_1800079e0(param_2);
    FUN_1800079e0(param_3);
    puVar9 = auStackY_138;
    goto LAB_180209d96;
  }
  uVar7 = (ulonglong)local_68[0];
  uVar10 = (ulonglong)local_68[0];
  local_50 = (PUCHAR)0x0;
  pUStack_48 = (PUCHAR)0x0;
  local_40 = (PUCHAR)0x0;
  if (local_68[0] == 0) {
LAB_1802098d1:
    local_38[0] = 0;
    if (*(ulonglong *)(param_3 + 0x18) < 0x10) {
      pUVar4 = param_3;
    }
    else {
      pUVar4 = *(PUCHAR *)param_3;
    }
    NVar3 = BCryptEncrypt(local_60,pUVar4,*(ULONG *)(param_3 + 0x10),(void *)0x0,(PUCHAR)0x0,0,
                          local_50,local_68[0],local_38,2);
    if (NVar3 < 0) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      FUN_180007360(param_1,&DAT_1803f5d5d,0);
      if (local_50 != (PUCHAR)0x0) {
        uVar7 = (longlong)local_40 - (longlong)local_50;
        if (uVar7 < 0x1000) {
          pUVar4 = local_50;
        }
        else {
          if ((PUCHAR)0x1f < local_50 + (-8 - (longlong)*(PUCHAR *)(local_50 + -8)))
          goto LAB_180209bb3;
          uVar7 = uVar7 + 0x27;
          pUVar4 = *(PUCHAR *)(local_50 + -8);
        }
        FUN_18027ac90(pUVar4,uVar7);
        local_50 = (PUCHAR)0x0;
        pUStack_48 = (PUCHAR)0x0;
        local_40 = (PUCHAR)0x0;
      }
      if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
        BCryptDestroyKey(local_60);
      }
      if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
        BCryptCloseAlgorithmProvider(local_58,0);
      }
      puVar9 = auStackY_138;
      if (local_80 != (PUCHAR)0x0) {
        uVar7 = alStack_78[1] - (longlong)local_80;
        if (uVar7 < 0x1000) {
          pUVar4 = local_80;
        }
        else {
          if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)*(PUCHAR *)(local_80 + -8)))
          goto LAB_180209c38;
          uVar7 = uVar7 + 0x27;
          pUVar4 = *(PUCHAR *)(local_80 + -8);
        }
        FUN_18027ac90(pUVar4,uVar7);
        local_80 = (PUCHAR)0x0;
        alStack_78[0] = 0;
        alStack_78[1] = 0;
      }
      puVar9 = auStackY_138;
      if (local_c8[3] != 0) {
        uVar7 = local_c8[5] - local_c8[3];
        if (uVar7 < 0x1000) {
          lVar5 = local_c8[3];
        }
        else {
          if (0x1f < (local_c8[3] - *(longlong *)(local_c8[3] + -8)) - 8U) goto LAB_180209c93;
          uVar7 = uVar7 + 0x27;
          lVar5 = *(longlong *)(local_c8[3] + -8);
        }
        FUN_18027ac90(lVar5,uVar7);
        local_c8[3] = 0;
        local_c8[4] = 0;
        local_c8[5] = 0;
      }
      puVar9 = auStackY_138;
      if (local_c8[6] != 0) {
        uVar7 = local_c8[8] - local_c8[6];
        if (uVar7 < 0x1000) {
          lVar5 = local_c8[6];
        }
        else {
          if (0x1f < (local_c8[6] - *(longlong *)(local_c8[6] + -8)) - 8U) goto LAB_180209cee;
          uVar7 = uVar7 + 0x27;
          lVar5 = *(longlong *)(local_c8[6] + -8);
        }
        FUN_18027ac90(lVar5,uVar7);
        local_c8[6] = 0;
        local_c8[7] = 0;
        local_c8[8] = 0;
      }
      puVar9 = auStackY_138;
      if (local_c8[0] != 0) {
        uVar7 = local_c8[2] - local_c8[0];
        if (uVar7 < 0x1000) {
          lVar5 = local_c8[0];
        }
        else {
          if (0x1f < (local_c8[0] - *(longlong *)(local_c8[0] + -8)) - 8U) goto LAB_180209d46;
          uVar7 = uVar7 + 0x27;
          lVar5 = *(longlong *)(local_c8[0] + -8);
        }
        FUN_18027ac90(lVar5,uVar7);
        local_c8[0] = 0;
        local_c8[1] = 0;
        local_c8[2] = 0;
      }
      FUN_1800079e0(param_2);
      FUN_1800079e0(param_3);
      puVar9 = auStackY_138;
      goto LAB_180209d96;
    }
    FUN_18020b890(&local_50,local_38[0]);
    FUN_180208970(param_1,local_50,(longlong)pUStack_48 - (longlong)local_50);
    puVar9 = auStackY_138;
    puVar8 = auStackY_138;
    if (local_50 != (PUCHAR)0x0) {
      pUVar4 = local_50;
      if ((ulonglong)((longlong)local_40 - (longlong)local_50) < 0x1000) goto LAB_180209bba;
      pUVar4 = *(PUCHAR *)(local_50 + -8);
      puVar9 = auStackY_138;
      if ((PUCHAR)0x1f < local_50 + (-8 - (longlong)pUVar4)) goto LAB_180209bb3;
      goto LAB_180209bbd;
    }
  }
  else {
    if (uVar7 < 0x1000) {
      local_50 = (PUCHAR)FUN_18027a7c0(uVar10);
LAB_1802098a1:
      pUVar4 = local_50 + uVar10;
      local_40 = pUVar4;
      FUN_180304a60(local_50,0,uVar10);
      pUStack_48 = pUVar4;
      goto LAB_1802098d1;
    }
    if (uVar7 + 0x27 <= uVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_180001a50();
    }
    lVar5 = FUN_18027a7c0();
    if (lVar5 != 0) {
      local_50 = (PUCHAR)(lVar5 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(local_50 + -8) = lVar5;
      goto LAB_1802098a1;
    }
LAB_180209bb3:
    pcVar1 = (code *)swi(0x29);
    pUVar4 = (PUCHAR)(*pcVar1)(5);
    puVar8 = auStackY_130;
LAB_180209bba:
    puVar9 = puVar8;
LAB_180209bbd:
    *(undefined8 *)(puVar9 + -8) = 0x180209bc2;
    FUN_18027ac90(pUVar4);
    *(undefined8 *)(puVar9 + 0xe8) = 0;
    *(undefined8 *)(puVar9 + 0xf0) = 0;
    *(undefined8 *)(puVar9 + 0xf8) = 0;
  }
  if (*(BCRYPT_KEY_HANDLE *)(puVar9 + 0xd8) != (BCRYPT_KEY_HANDLE)0x0) {
    *(undefined8 *)(puVar9 + -8) = 0x180209be9;
    BCryptDestroyKey(*(BCRYPT_KEY_HANDLE *)(puVar9 + 0xd8));
  }
  if (*(BCRYPT_ALG_HANDLE *)(puVar9 + 0xe0) != (BCRYPT_ALG_HANDLE)0x0) {
    *(undefined8 *)(puVar9 + -8) = 0x180209bff;
    BCryptCloseAlgorithmProvider(*(BCRYPT_ALG_HANDLE *)(puVar9 + 0xe0),0);
  }
  lVar5 = *(longlong *)(puVar9 + 0xb8);
  if (lVar5 != 0) {
    if ((ulonglong)(*(longlong *)(puVar9 + 200) - lVar5) < 0x1000) {
LAB_180209c3f:
      lVar6 = lVar5;
    }
    else {
      lVar6 = *(longlong *)(lVar5 + -8);
      if (0x1f < (lVar5 - lVar6) - 8U) goto LAB_180209c38;
    }
    *(undefined8 *)(puVar9 + -8) = 0x180209c47;
    FUN_18027ac90(lVar6);
    *(undefined8 *)(puVar9 + 0xb8) = 0;
    *(undefined8 *)(puVar9 + 0xc0) = 0;
    *(undefined8 *)(puVar9 + 200) = 0;
  }
  lVar5 = *(longlong *)(puVar9 + 0x88);
  if (lVar5 != 0) {
    if ((ulonglong)(*(longlong *)(puVar9 + 0x98) - lVar5) < 0x1000) goto LAB_180209c9a;
    lVar6 = *(longlong *)(lVar5 + -8);
    if (0x1f < (lVar5 - lVar6) - 8U) goto LAB_180209c93;
LAB_180209c9d:
    *(undefined8 *)(puVar9 + -8) = 0x180209ca2;
    FUN_18027ac90(lVar6);
    *(undefined8 *)(puVar9 + 0x88) = 0;
    *(undefined8 *)(puVar9 + 0x90) = 0;
    *(undefined8 *)(puVar9 + 0x98) = 0;
  }
  lVar5 = *(longlong *)(puVar9 + 0xa0);
  if (lVar5 != 0) {
    if ((ulonglong)(*(longlong *)(puVar9 + 0xb0) - lVar5) < 0x1000) {
LAB_180209cf5:
      lVar6 = lVar5;
    }
    else {
      lVar6 = *(longlong *)(lVar5 + -8);
      if (0x1f < (lVar5 - lVar6) - 8U) goto LAB_180209cee;
    }
    *(undefined8 *)(puVar9 + -8) = 0x180209cfd;
    FUN_18027ac90(lVar6);
    *(undefined8 *)(puVar9 + 0xa0) = 0;
    *(undefined8 *)(puVar9 + 0xa8) = 0;
    *(undefined8 *)(puVar9 + 0xb0) = 0;
  }
  lVar5 = *(longlong *)(puVar9 + 0x70);
  if (lVar5 != 0) {
    if ((ulonglong)(*(longlong *)(puVar9 + 0x80) - lVar5) < 0x1000) {
LAB_180209d4d:
      lVar6 = lVar5;
    }
    else {
      lVar6 = *(longlong *)(lVar5 + -8);
      if (0x1f < (lVar5 - lVar6) - 8U) {
LAB_180209d46:
        pcVar1 = (code *)swi(0x29);
        lVar5 = (*pcVar1)(5);
        puVar9 = puVar9 + 8;
        goto LAB_180209d4d;
      }
    }
    *(undefined8 *)(puVar9 + -8) = 0x180209d55;
    FUN_18027ac90(lVar6);
    *(undefined8 *)(puVar9 + 0x70) = 0;
    *(undefined8 *)(puVar9 + 0x78) = 0;
    *(undefined8 *)(puVar9 + 0x80) = 0;
  }
  *(undefined8 *)(puVar9 + -8) = 0x180209d6e;
  FUN_1800079e0(param_2);
  *(undefined8 *)(puVar9 + -8) = 0x180209d77;
  FUN_1800079e0(param_3);
LAB_180209d96:
  *(undefined8 *)(puVar9 + -8) = 0x180209da6;
  return param_1;
}


```

## FUN_180242840 @ 180242840

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180242840(longlong param_1,int *param_2,SOCKET *param_3)

{
  int iVar1;
  SOCKET SVar2;
  undefined8 uVar3;
  undefined1 auStack_148 [32];
  undefined1 local_128 [256];
  ulonglong local_28;

  local_28 = DAT_180496b80 ^ (ulonglong)auStack_148;
  if (*(longlong *)(param_1 + 0x240) == 0) {
    SVar2 = socket(*param_2,param_2[1],param_2[2]);
    *param_3 = SVar2;
    if ((SVar2 == 0xffffffffffffffff) && (iVar1 = WSAGetLastError(), iVar1 == 8)) {
      return 0x1b;
    }
  }
  else {
    FUN_180220870(param_1,1);
    SVar2 = (**(code **)(param_1 + 0x240))(*(undefined8 *)(param_1 + 0x248),0,param_2);
    *param_3 = SVar2;
    FUN_180220870(param_1,0);
  }
  if (*param_3 == 0xffffffffffffffff) {
    iVar1 = WSAGetLastError();
    uVar3 = FUN_180268950(iVar1,local_128,0x100);
    FUN_18023bcf0(param_1,"failed to open socket: %s",uVar3);
    uVar3 = 7;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


```

## FUN_180240b00 @ 180240b00

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_180240b00(longlong *param_1,longlong param_2,char *param_3,undefined8 param_4,
                 undefined8 *param_5)

{
  longlong lVar1;
  undefined8 uVar2;
  char cVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  int iVar7;
  undefined1 auStack_178 [32];
  int local_158;
  undefined8 local_150;
  undefined1 local_148 [256];
  ulonglong local_48;

  local_48 = DAT_180496b80 ^ (ulonglong)auStack_178;
  lVar1 = param_1[2];
  iVar7 = 0;
  *param_5 = 0;
  iVar4 = recv(*(SOCKET *)(lVar1 + 0x98),param_3,(int)param_4,0);
  cVar3 = FUN_18021f4c0((longlong)iVar4,param_5);
  if (cVar3 == '\0') {
    iVar4 = WSAGetLastError();
    if (iVar4 == 0x2733) {
      iVar7 = 0x51;
    }
    else {
      uVar5 = FUN_180268950(iVar4,local_148,0x100);
      FUN_18023bcf0(param_2,"Recv failure: %s",uVar5);
      *(int *)(param_2 + 0xa50) = iVar4;
      iVar7 = 0x38;
    }
  }
  if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
      ((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8)))
      )) && (0 < *(int *)(*param_1 + 0xc))) {
    local_150 = *param_5;
    local_158 = iVar7;
    FUN_18023be60(param_2,param_1,"recv(len=%zu) -> %d, %zu",param_4);
  }
  if ((iVar7 == 0) && ((*(byte *)(lVar1 + 0x150) & 1) == 0)) {
    puVar6 = (undefined8 *)FUN_180243560(param_2);
    uVar5 = *puVar6;
    uVar2 = puVar6[1];
    *(uint *)(lVar1 + 0x150) = *(uint *)(lVar1 + 0x150) | 1;
    *(undefined8 *)(lVar1 + 0x128) = uVar5;
    *(undefined8 *)(lVar1 + 0x130) = uVar2;
  }
  return iVar7;
}


```

## FUN_180240120 @ 180240120

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180240120(longlong *param_1,longlong param_2,undefined1 *param_3)

{
  char *pcVar1;
  int iVar2;
  undefined1 auStack_438 [32];
  char local_418 [1024];
  ulonglong local_18;

  local_18 = DAT_180496b80 ^ (ulonglong)auStack_438;
  if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) {
    pcVar1 = (char *)param_1[2];
    if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
        ((*(longlong *)(param_2 + 0x1030) == 0 ||
         (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc))) {
      FUN_18023be60(param_2,param_1,"cf_socket_shutdown, fd=%zu",*(undefined8 *)(pcVar1 + 0x98));
    }
    if (((*(longlong *)(pcVar1 + 0x98) != -1) && (*pcVar1 == '\x03')) &&
       (iVar2 = FUN_180268920(*(longlong *)(pcVar1 + 0x98),1), -1 < iVar2)) {
      recv(*(SOCKET *)(pcVar1 + 0x98),local_418,0x400,0);
    }
  }
  *param_3 = 1;
  return 0;
}


```

## FUN_1802239d0 @ 1802239d0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
FUN_1802239d0(longlong param_1,longlong *param_2,uint param_3,longlong param_4,uint param_5,
             undefined4 param_6,char param_7,int *param_8)

{
  SOCKET s;
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  ushort uVar6;
  int iVar7;
  ulonglong uVar8;
  longlong lVar9;
  ulonglong uVar10;
  byte bVar11;
  ushort uVar12;
  longlong lVar13;
  uint uVar14;
  undefined1 auStackY_c8 [32];
  ulonglong local_90;
  ulonglong local_88;
  longlong local_80;
  int *local_78;
  uint local_70 [12];
  ulonglong local_40;

  local_40 = DAT_180496b80 ^ (ulonglong)auStackY_c8;
  iVar7 = 0;
  uVar8 = 0;
  local_78 = param_8;
  local_80 = param_4;
  if ((int)param_2[1] == 0) {
LAB_180223b18:
    if (param_7 == '\0') {
      *local_78 = 0;
      return 0;
    }
    iVar3 = 0;
    lVar13 = local_80;
  }
  else {
    do {
      uVar12 = *(ushort *)(*param_2 + 8 + uVar8 * 0x10);
      bVar11 = -((uVar12 & 0x300) != 0) & 0x29;
      if (((uVar12 & 0x400) != 0) && (bVar11 = 0x2d, (uVar12 & 0x300) == 0)) {
        bVar11 = 4;
      }
      if ((uVar12 & 0x10) != 0) {
        s = *(SOCKET *)(*param_2 + uVar8 * 0x10);
        local_88 = CONCAT44(local_88._4_4_,4);
        bVar11 = bVar11 | 0x32;
        iVar3 = getsockopt(s,0xffff,0x1008,(char *)&local_90,(int *)&local_88);
        if ((iVar3 == 0) && ((int)local_90 == 1)) {
          send(s,(char *)0x0,0,0);
        }
      }
      if ((bVar11 != 0) &&
         (iVar3 = WSAEventSelect(*(undefined8 *)(*param_2 + uVar8 * 0x10),
                                 *(undefined8 *)(param_1 + 0x2b0),bVar11), iVar3 != 0)) {
        uVar5 = 3;
        goto LAB_180223d0e;
      }
      piVar2 = local_78;
      lVar13 = local_80;
      uVar14 = *(uint *)(param_2 + 1);
      uVar8 = uVar8 + 1;
    } while (uVar8 < uVar14);
    if (uVar14 == 0) goto LAB_180223b18;
    iVar3 = FUN_18024bdf0(*param_2,(ulonglong)uVar14,0);
    if (iVar3 < 0) {
      *piVar2 = 0;
      return 0xc;
    }
    if (iVar3 != 0) goto LAB_180223b79;
  }
  WSAWaitForMultipleEvents(1,param_1 + 0x2b0,0,param_6);
LAB_180223b79:
  local_88 = (ulonglong)param_5;
  uVar8 = 0;
  local_90 = (ulonglong)param_3;
  iVar7 = iVar3;
  if (param_5 != 0) {
    do {
      local_70[0] = 0;
      lVar9 = uVar8 * 0x10;
      uVar5 = *(undefined8 *)(lVar13 + lVar9);
      iVar4 = WSAEnumNetworkEvents(uVar5,0,local_70);
      if (iVar4 == 0) {
        uVar6 = (ushort)((local_70[0] & 0x29) != 0);
        if ((local_70[0] & 0x32) != 0) {
          uVar6 = ((local_70[0] & 0x29) != 0) + 4;
        }
        uVar12 = uVar6 | 2;
        if ((local_70[0] & 4) == 0) {
          uVar12 = uVar6;
        }
        if (iVar3 != 0) {
          WSAEventSelect(uVar5,*(undefined8 *)(param_1 + 0x2b0),0);
          goto LAB_180223c3e;
        }
        if (local_70[0] != 0) {
          iVar7 = iVar7 + 1;
        }
        WSAEventSelect();
      }
      else {
        WSAEventSelect(uVar5,*(undefined8 *)(param_1 + 0x2b0),0);
        uVar12 = 0;
        if (iVar3 != 0) {
LAB_180223c3e:
          uVar14 = (uint)*(short *)(*param_2 + 10 + local_90 * 0x10 + lVar9);
          uVar6 = uVar12 | 1;
          if ((uVar14 & 0x300) == 0) {
            uVar6 = uVar12;
          }
          uVar1 = uVar6 | 4;
          if ((uVar14 & 0x10) == 0) {
            uVar1 = uVar6;
          }
          uVar12 = uVar1 | 2;
          if ((uVar14 >> 10 & 1) == 0) {
            uVar12 = uVar1;
          }
        }
      }
      uVar8 = uVar8 + 1;
      *(ushort *)(local_80 + 10 + lVar9) = uVar12;
      lVar13 = local_80;
    } while (uVar8 < local_88);
  }
  uVar8 = local_90;
  uVar10 = 0;
  if (param_3 != 0) {
    do {
      local_70[0] = 0;
      iVar4 = WSAEnumNetworkEvents(*(undefined8 *)(*param_2 + uVar10 * 0x10),0,local_70);
      if ((iVar4 == 0 && iVar3 == 0) && (local_70[0] != 0)) {
        iVar7 = iVar7 + 1;
      }
      WSAEventSelect(*(undefined8 *)(*param_2 + uVar10 * 0x10),*(undefined8 *)(param_1 + 0x2b0),0);
      uVar10 = uVar10 + 1;
    } while (uVar10 < uVar8);
  }
  WSAResetEvent(*(undefined8 *)(param_1 + 0x2b0));
  uVar5 = 0;
LAB_180223d0e:
  *local_78 = iVar7;
  return uVar5;
}


```

## FUN_1802408d0 @ 1802408d0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4
FUN_1802408d0(longlong *param_1,longlong param_2,char *param_3,undefined8 param_4,undefined8 param_5
             ,undefined8 *param_6)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char cVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined1 auStackY_1b8 [32];
  int local_168 [4];
  undefined1 local_158 [256];
  ulonglong local_58;

  local_58 = DAT_180496b80 ^ (ulonglong)auStackY_1b8;
  lVar1 = param_1[2];
  *param_6 = 0;
  uVar2 = *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8);
  *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8) = *(undefined8 *)(lVar1 + 0x98);
  iVar7 = send(*(SOCKET *)(lVar1 + 0x98),param_3,(int)param_4,0);
  cVar6 = FUN_18021f4c0((longlong)iVar7,param_6);
  if (cVar6 == '\0') {
    iVar7 = WSAGetLastError();
    if (iVar7 == 0x2733) {
      uVar11 = 0x51;
    }
    else {
      uVar8 = FUN_180268950(iVar7,local_158,0x100);
      FUN_18023bcf0(param_2,"Send failure: %s",uVar8);
      *(int *)(param_2 + 0xa50) = iVar7;
      uVar11 = 0x37;
    }
  }
  else {
    uVar11 = 0;
    uVar8 = FUN_180243560(param_2);
    lVar9 = FUN_180247620(uVar8,lVar1 + 0x138);
    if (1000 < lVar9) {
      iVar7 = WSAIoctl(*(undefined8 *)(lVar1 + 0x98),0x4004747b,0,0);
      if (((iVar7 == 0) && (local_168[0] != *(int *)(lVar1 + 0x148))) &&
         (iVar7 = setsockopt(*(SOCKET *)(lVar1 + 0x98),0xffff,0x1001,(char *)local_168,4),
         iVar7 == 0)) {
        *(int *)(lVar1 + 0x148) = local_168[0];
      }
      puVar10 = (undefined4 *)FUN_180243560(param_2);
      uVar3 = puVar10[1];
      uVar4 = puVar10[2];
      uVar5 = puVar10[3];
      *(undefined4 *)(lVar1 + 0x138) = *puVar10;
      *(undefined4 *)(lVar1 + 0x13c) = uVar3;
      *(undefined4 *)(lVar1 + 0x140) = uVar4;
      *(undefined4 *)(lVar1 + 0x144) = uVar5;
    }
  }
  if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
      ((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8)))
      )) && (0 < *(int *)(*param_1 + 0xc))) {
    FUN_18023be60(param_2,param_1,"send(len=%zu) -> %d, %zu",param_4);
  }
  *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8) = uVar2;
  return uVar11;
}


```

## FUN_180241040 @ 180241040

```c

int FUN_180241040(longlong *param_1,longlong param_2,undefined1 *param_3)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 in_stack_ffffffffffffffd0;
  char *pcVar5;
  undefined4 uVar6;

  uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) {
    *param_3 = 1;
    return 0;
  }
  pcVar1 = (char *)param_1[2];
  *param_3 = 0;
  iVar3 = 7;
  if (*(longlong *)(pcVar1 + 0x98) == -1) {
    iVar3 = FUN_180242100();
    if (iVar3 == 0) {
      if (*pcVar1 == '\x05') {
        pcVar2 = (char *)param_1[2];
        iVar3 = connect(*(SOCKET *)(pcVar2 + 0x98),(sockaddr *)(pcVar2 + 0x18),
                        *(int *)(pcVar2 + 0x14));
        if (iVar3 == -1) {
          iVar3 = WSAGetLastError();
          iVar3 = FUN_180242790(param_2,pcVar2 + 0xa0,iVar3);
          if (iVar3 != 0) {
            return iVar3;
          }
        }
        else {
          *(uint *)(pcVar2 + 0x150) = *(uint *)(pcVar2 + 0x150) | 8;
          FUN_180242560(param_1,param_2);
          if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
              ((*(longlong *)(param_2 + 0x1030) == 0 ||
               (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
             (0 < *(int *)(*param_1 + 0xc))) {
            pcVar5 = pcVar2 + 0xce;
            puVar4 = &DAT_1803a7420;
            if (*pcVar2 == '\x05') {
              puVar4 = &DAT_1803a63c0;
            }
            FUN_18023be60(param_2,param_1,"%s socket %zu connected: [%s:%d] -> [%s:%d]",puVar4,
                          *(undefined8 *)(pcVar2 + 0x98),pcVar5,*(undefined2 *)(pcVar2 + 0xfe),
                          pcVar2 + 0xa0,*(undefined2 *)(pcVar2 + 0xfc));
            uVar6 = (undefined4)((ulonglong)pcVar5 >> 0x20);
          }
        }
        iVar3 = 0;
        if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
            ((*(longlong *)(param_2 + 0x1030) == 0 ||
             (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
           (0 < *(int *)(*param_1 + 0xc))) {
          FUN_18023be60(param_2,param_1,"cf_udp_connect(), opened socket=%zu (%s:%d)",
                        *(undefined8 *)(pcVar1 + 0x98),pcVar1 + 0xce,
                        CONCAT44(uVar6,(uint)*(ushort *)(pcVar1 + 0xfe)));
        }
      }
      *param_3 = 1;
      *(uint *)((longlong)param_1 + 0x24) = *(uint *)((longlong)param_1 + 0x24) | 1;
    }
    else if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
             ((*(longlong *)(param_2 + 0x1030) == 0 ||
              (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
            (0 < *(int *)(*param_1 + 0xc))) {
      FUN_18023be60(param_2,param_1,"cf_udp_connect(), open failed -> %d",iVar3);
    }
  }
  return iVar3;
}


```

## FUN_180240350 @ 180240350

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_180240350(longlong *param_1,longlong param_2,undefined1 *param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  longlong lVar3;
  longlong lVar4;
  SOCKET s;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  undefined4 *puVar13;
  char *pcVar14;
  undefined1 auStack_188 [32];
  longlong local_168;
  uint local_160;
  undefined8 local_158;
  undefined1 local_148 [256];
  ulonglong local_48;

  local_48 = DAT_180496b80 ^ (ulonglong)auStack_188;
  if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) {
LAB_180240739:
    *param_3 = 1;
    return 0;
  }
  lVar3 = param_1[2];
  iVar9 = 7;
  *param_3 = 0;
  if (*(longlong *)(lVar3 + 0x98) == -1) {
    iVar9 = FUN_180242100();
    if (iVar9 == 0) {
      if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) goto LAB_180240739;
      iVar10 = -1;
      if ((*(uint *)(param_1[3] + 0x2f0) >> 0x13 & 1) == 0) {
        lVar4 = param_1[2];
        iVar10 = connect(*(SOCKET *)(lVar4 + 0x98),(sockaddr *)(lVar4 + 0x18),*(int *)(lVar4 + 0x14)
                        );
      }
      iVar11 = WSAGetLastError();
      FUN_180242560(param_1,param_2);
      if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
          ((*(longlong *)(param_2 + 0x1030) == 0 ||
           (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc)))
      {
        local_168 = CONCAT44(local_168._4_4_,(uint)*(ushort *)(lVar3 + 0xfe));
        FUN_18023be60(param_2,param_1,"local address %s port %d...",lVar3 + 0xce);
      }
      if (iVar10 != -1) goto LAB_1802404bc;
      iVar9 = FUN_180242790(param_2,lVar3 + 0xa0,iVar11);
      goto LAB_18024046d;
    }
  }
  else {
LAB_1802404bc:
    uVar12 = FUN_18024c870(0xffffffffffffffff,0xffffffffffffffff,*(undefined8 *)(lVar3 + 0x98),0);
    if (uVar12 == 0) {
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
      pcVar14 = "not connected yet on fd=%zu";
LAB_180240627:
      FUN_18023be60(param_2,param_1,pcVar14,*(undefined8 *)(lVar3 + 0x98));
      return 0;
    }
    if ((uVar12 == 2) || ((*(uint *)(param_1[3] + 0x2f0) & 0x80000) != 0)) {
      cVar8 = FUN_180242c90(*(undefined8 *)(lVar3 + 0x98),lVar3 + 0x14c);
      if (cVar8 != '\0') {
        puVar13 = (undefined4 *)FUN_180243560(param_2);
        uVar5 = puVar13[1];
        uVar6 = puVar13[2];
        uVar7 = puVar13[3];
        *(undefined4 *)(lVar3 + 0x118) = *puVar13;
        *(undefined4 *)(lVar3 + 0x11c) = uVar5;
        *(undefined4 *)(lVar3 + 0x120) = uVar6;
        *(undefined4 *)(lVar3 + 0x124) = uVar7;
        FUN_180242560(param_1,param_2);
        *param_3 = 1;
        *(uint *)((longlong)param_1 + 0x24) = *(uint *)((longlong)param_1 + 0x24) | 1;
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
        pcVar14 = "connected on fd=%zu";
        goto LAB_180240627;
      }
    }
    else if ((uVar12 & 4) != 0) {
      if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
          ((*(longlong *)(param_2 + 0x1030) == 0 ||
           (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc)))
      {
        FUN_18023be60(param_2,param_1,"poll/select error on fd=%zu",*(undefined8 *)(lVar3 + 0x98));
      }
      FUN_180242c90(*(undefined8 *)(lVar3 + 0x98),lVar3 + 0x14c);
      iVar9 = 7;
      goto LAB_180240476;
    }
LAB_18024046d:
    if (iVar9 == 0) {
      return 0;
    }
  }
LAB_180240476:
  FUN_180242560(param_1,param_2);
  if (*(int *)(lVar3 + 0x14c) == 0) {
    FUN_1802515f0(local_148,0x100,"peer closed",0xb);
  }
  else {
    *(int *)(param_2 + 0xa50) = *(int *)(lVar3 + 0x14c);
    WSASetLastError(*(int *)(lVar3 + 0x14c));
    FUN_180268950(*(undefined4 *)(lVar3 + 0x14c),local_148,0x100);
  }
  s = *(SOCKET *)(lVar3 + 0x98);
  if (s == 0xffffffffffffffff) goto LAB_1802406bb;
  lVar4 = param_1[3];
  if (lVar4 == 0) {
LAB_1802406a7:
    closesocket(s);
  }
  else {
    if (*(longlong *)(lVar4 + 0x40) == 0) {
      FUN_180220650(param_2,s);
      goto LAB_1802406a7;
    }
    FUN_180220650(param_2,s);
    FUN_180220870(param_2,1);
    (**(code **)(lVar4 + 0x40))(*(undefined8 *)(lVar4 + 0x48),s);
    FUN_180220870(param_2,0);
  }
  *(undefined8 *)(lVar3 + 0x98) = 0xffffffffffffffff;
LAB_1802406bb:
  if (((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
     ((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))
     ) {
    uVar1 = *(ushort *)(lVar3 + 0xfe);
    uVar2 = *(undefined2 *)(lVar3 + 0xfc);
    local_158 = FUN_180268950(*(undefined4 *)(lVar3 + 0x14c),local_148,0x100);
    local_168 = lVar3 + 0xce;
    local_160 = (uint)uVar1;
    FUN_18023bde0(param_2,"connect to %s port %u from %s port %d failed: %s",lVar3 + 0xa0,uVar2);
  }
  *param_3 = 0;
  return iVar9;
}


```
