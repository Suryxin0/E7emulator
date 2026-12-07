# Ghidra selected function decompilations

Generated locally for protocol-boundary reconnaissance.

## FUN_18001ab90 @ 18001ab90

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

bool FUN_18001ab90(undefined8 *param_1,undefined2 param_2,byte param_3,undefined8 param_4,
                  undefined8 param_5,undefined8 param_6,undefined8 *param_7)

{
  int iVar1;
  undefined8 *puVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 ****ppppuVar8;
  bool bVar9;
  undefined1 auStack_218 [32];
  undefined8 local_1f8;
  undefined8 local_1f0;
  undefined8 local_1e8;
  byte local_1d8;
  longlong local_1d0;
  undefined1 local_1c8 [32];
  longlong local_1a8;
  longlong local_1a0;
  undefined1 local_198 [32];
  undefined8 ****local_178 [3];
  ulonglong local_160;
  undefined8 ****local_158 [3];
  ulonglong local_140;
  undefined1 local_138 [8];
  undefined1 local_130 [128];
  undefined **local_b0 [13];
  ulonglong local_48;

  local_48 = DAT_1806efbc0 ^ (ulonglong)auStack_218;
  local_1d8 = param_3;
  puVar2 = (undefined8 *)FUN_18001aa3c(local_1c8,param_6);
  if (7 < (ulonglong)puVar2[3]) {
    puVar2 = (undefined8 *)*puVar2;
  }
  local_1f8 = (ulonglong)local_1f8._4_4_ << 0x20;
  lVar3 = WinHttpOpen(puVar2,0,0,0);
  local_1d0 = lVar3;
  FUN_180201764(local_1c8);
  if (lVar3 == 0) {
    bVar9 = false;
  }
  else {
    local_1f8 = CONCAT44(local_1f8._4_4_,5000);
    WinHttpSetTimeouts(lVar3,5000,5000,5000);
    if (7 < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    lVar4 = WinHttpConnect(lVar3,param_1,param_2,0);
    local_1a8 = lVar4;
    if (lVar4 == 0) {
      WinHttpCloseHandle(lVar3);
      bVar9 = false;
    }
    else {
      uVar5 = FUN_18001aa3c(local_198,param_4);
      uVar5 = FUN_180166ae0(local_1c8,L"/api/",uVar5);
      FUN_180167c18(local_178,uVar5,L"/envelope/");
      FUN_180201764(local_1c8);
      FUN_180201764(local_198);
      ppppuVar8 = local_178;
      if (7 < local_160) {
        ppppuVar8 = local_178[0];
      }
      local_1e8 = CONCAT44(local_1e8._4_4_,(uint)local_1d8 << 0x17);
      local_1f0 = 0;
      local_1f8 = 0;
      lVar6 = WinHttpOpenRequest(lVar4,L"POST",ppppuVar8,0);
      local_1a0 = lVar6;
      if (lVar6 == 0) {
        FUN_180201764(local_178);
        WinHttpCloseHandle(lVar4);
        WinHttpCloseHandle(lVar3);
        bVar9 = false;
      }
      else {
        FUN_180455320(local_138,0,0xe8);
        FUN_1801a5084(local_138);
        uVar5 = FUN_180166b58(local_138,L"X-Sentry-Auth: Sentry sentry_version=7, sentry_key=");
        puVar7 = (undefined8 *)FUN_18001aa3c(local_1c8,param_5);
        puVar2 = puVar7 + 2;
        if (7 < (ulonglong)puVar7[3]) {
          puVar7 = (undefined8 *)*puVar7;
        }
        uVar5 = FUN_1801aa10c(uVar5,puVar7,*puVar2);
        uVar5 = FUN_180166b58(uVar5,L", sentry_client=");
        puVar7 = (undefined8 *)FUN_18001aa3c(local_198,param_6);
        puVar2 = puVar7 + 2;
        if (7 < (ulonglong)puVar7[3]) {
          puVar7 = (undefined8 *)*puVar7;
        }
        uVar5 = FUN_1801aa10c(uVar5,puVar7,*puVar2);
        FUN_180166b58(uVar5,L"\r\nContent-Type: application/x-sentry-envelope");
        FUN_180201764(local_198);
        FUN_180201764(local_1c8);
        FUN_180201f7c(local_130,local_158);
        ppppuVar8 = local_158;
        if (7 < local_140) {
          ppppuVar8 = local_158[0];
        }
        WinHttpAddRequestHeaders(lVar6,ppppuVar8,0xffffffff,0xa0000000);
        puVar2 = param_7 + 2;
        if (0xf < (ulonglong)param_7[3]) {
          param_7 = (undefined8 *)*param_7;
        }
        local_1e8 = 0;
        local_1f0 = CONCAT44(local_1f0._4_4_,*(undefined4 *)puVar2);
        local_1f8 = CONCAT44(local_1f8._4_4_,*(undefined4 *)puVar2);
        iVar1 = WinHttpSendRequest(lVar6,0,0,param_7);
        if (iVar1 == 0) {
          FUN_180201764(local_158);
          FUN_1801a5008(local_b0);
          local_b0[0] = std::ios_base::vftable;
          FUN_1803ca030(local_b0);
          WinHttpCloseHandle(lVar6);
          FUN_180201764(local_178);
          WinHttpCloseHandle(lVar4);
          WinHttpCloseHandle(lVar3);
          bVar9 = false;
        }
        else {
          iVar1 = WinHttpReceiveResponse(lVar6,0);
          bVar9 = iVar1 != 0;
          FUN_180201764(local_158);
          FUN_1801a5008(local_b0);
          local_b0[0] = std::ios_base::vftable;
          FUN_1803ca030(local_b0);
          WinHttpCloseHandle(lVar6);
          FUN_180201764(local_178);
          WinHttpCloseHandle(lVar4);
          WinHttpCloseHandle(lVar3);
        }
      }
    }
  }
  return bVar9;
}


```

## FUN_18004cb20 @ 18004cb20

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00018004cd2e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 * FUN_18004cb20(longlong param_1,undefined4 *param_2,int *param_3,wchar_t *param_4)

{
  ulonglong *puVar1;
  char *pcVar2;
  int *piVar3;
  undefined1 auVar4 [16];
  undefined4 uVar5;
  undefined4 uVar6;
  longlong *plVar7;
  int iVar8;
  DWORD DVar9;
  undefined4 uVar10;
  int iVar11;
  uint uVar12;
  longlong lVar13;
  longlong lVar14;
  undefined8 *puVar15;
  ulonglong uVar16;
  size_t sVar17;
  char *pcVar18;
  undefined8 *puVar19;
  undefined8 uVar20;
  undefined8 *****pppppuVar21;
  char *pcVar22;
  wchar_t *pwVar23;
  ulonglong uVar24;
  longlong *plVar25;
  longlong *plVar26;
  char *pcVar27;
  ulonglong uVar28;
  undefined8 uVar29;
  uint uVar30;
  undefined1 auStack_758 [32];
  DWORD *local_738;
  undefined8 local_730;
  undefined8 local_728;
  uint local_718;
  wchar_t *local_708;
  wchar_t **local_700;
  wchar_t *local_6f8;
  undefined8 *****local_6f0;
  wchar_t *local_6e8;
  longlong *local_6e0;
  longlong *plStack_6d8;
  char *local_6d0;
  undefined1 local_6c8 [32];
  wchar_t *local_6a8;
  undefined8 uStack_6a0;
  wchar_t *local_698;
  wchar_t **local_690;
  undefined4 *local_688;
  longlong *local_680;
  undefined1 *local_678;
  wchar_t *local_668;
  undefined8 *local_660;
  int *local_658;
  char *local_648;
  undefined8 local_640;
  undefined1 local_638;
  undefined1 local_637;
  ulonglong local_630;
  undefined8 uStack_628;
  undefined8 local_620;
  undefined8 local_618;
  undefined8 local_610;
  undefined8 uStack_608;
  undefined8 local_600;
  undefined8 local_5f8;
  undefined8 local_5f0;
  undefined2 local_5e8;
  wchar_t *local_5d8;
  undefined8 local_5d0;
  undefined1 local_5c8 [32];
  undefined **local_5a8 [23];
  undefined **local_4f0 [15];
  undefined1 local_478 [32];
  undefined1 local_458 [32];
  undefined8 local_438;
  undefined8 local_430;
  undefined8 *****local_428;
  undefined8 local_420;
  DWORD local_418;
  undefined4 *local_410;
  longlong *local_408 [2];
  undefined4 local_3f8;
  undefined1 local_3f4 [16];
  int local_3e4;
  wchar_t *local_3e0;
  undefined4 local_3d8;
  undefined2 local_3d4;
  longlong local_3b0;
  undefined4 local_3a8;
  undefined8 *****local_388;
  undefined8 uStack_380;
  ulonglong local_378;
  ulonglong uStack_370;
  DWORD local_368 [2];
  ulonglong local_360;
  undefined1 local_358 [4];
  uint local_354;
  uint local_350 [2];
  undefined8 *****local_348;
  undefined8 uStack_340;
  undefined8 local_338;
  ulonglong uStack_330;
  uint local_328;
  undefined4 local_324;
  undefined8 *****local_320;
  undefined8 uStack_318;
  ulonglong local_310;
  ulonglong local_308;
  wchar_t *local_300;
  wchar_t *pwStack_2f8;
  undefined8 local_2f0;
  undefined8 local_2e0;
  undefined8 *****local_2d8;
  undefined8 uStack_2d0;
  undefined8 *****local_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  ulonglong uStack_2a8;
  undefined4 local_2a0 [2];
  longlong local_298;
  longlong lStack_290;
  undefined8 local_288;
  wchar_t *local_280;
  longlong lStack_278;
  undefined8 local_270;
  undefined4 local_268 [2];
  undefined8 *****local_260 [2];
  undefined4 local_250;
  undefined4 uStack_24c;
  ulonglong local_248;
  longlong local_240;
  longlong **local_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined1 local_208 [96];
  undefined1 local_1a8 [48];
  undefined1 local_178 [96];
  undefined1 local_118 [48];
  undefined1 local_e8 [96];
  undefined1 local_88 [48];
  ulonglong local_58;

  local_58 = DAT_1806efbc0 ^ (ulonglong)auStack_758;
  local_718 = 1;
  local_6a8 = L"Stove::PCSDK::WinHttpTransport::Execute";
  uStack_6a0 = 0x27;
  local_6f8 = param_4;
  local_658 = param_3;
  local_410 = param_2;
  FUN_18000cae4(local_178,&local_6a8,6);
  FUN_18004610c(param_2);
  local_718 = 1;
  local_638 = 0;
  local_637 = 0;
  uStack_628 = 0;
  local_620 = 0;
  local_618 = 0xf;
  local_630 = 0;
  uStack_608 = 0;
  local_600 = 0;
  local_5f8 = 0xf;
  local_610 = 0;
  local_5f0 = 0xffffffffffffffff;
  local_5e8 = 0;
  pcVar22 = *(char **)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8);
  pcVar27 = pcVar22 + 0x160;
  *pcVar27 = '\0';
  pcVar22[0x161] = '\0';
  puVar1 = (ulonglong *)(pcVar22 + 0x168);
  local_6d0 = pcVar27;
  local_648 = pcVar22;
  if (puVar1 != &local_630) {
    FUN_180201958(puVar1);
    *puVar1 = local_630;
    *(undefined8 *)(pcVar22 + 0x170) = uStack_628;
    pcVar22[0x178] = '\0';
    pcVar22[0x179] = '\0';
    pcVar22[0x17a] = '\0';
    pcVar22[0x17b] = '\0';
    pcVar22[0x17c] = '\0';
    pcVar22[0x17d] = '\0';
    pcVar22[0x17e] = '\0';
    pcVar22[0x17f] = '\0';
    pcVar22[0x180] = '\x0f';
    pcVar22[0x181] = '\0';
    pcVar22[0x182] = '\0';
    pcVar22[0x183] = '\0';
    pcVar22[0x184] = '\0';
    pcVar22[0x185] = '\0';
    pcVar22[0x186] = '\0';
    pcVar22[0x187] = '\0';
    local_630 = local_630 & 0xffffffffffffff00;
  }
  local_618 = 0xf;
  local_620 = 0;
  pcVar2 = pcVar22 + 0x188;
  if (pcVar2 != (char *)&local_610) {
    FUN_180201958(pcVar2);
    *(undefined8 *)pcVar2 = local_610;
    *(undefined8 *)(pcVar22 + 400) = uStack_608;
    pcVar22[0x198] = '\0';
    pcVar22[0x199] = '\0';
    pcVar22[0x19a] = '\0';
    pcVar22[0x19b] = '\0';
    pcVar22[0x19c] = '\0';
    pcVar22[0x19d] = '\0';
    pcVar22[0x19e] = '\0';
    pcVar22[0x19f] = '\0';
    pcVar22[0x1a0] = '\x0f';
    pcVar22[0x1a1] = '\0';
    pcVar22[0x1a2] = '\0';
    pcVar22[0x1a3] = '\0';
    pcVar22[0x1a4] = '\0';
    pcVar22[0x1a5] = '\0';
    pcVar22[0x1a6] = '\0';
    pcVar22[0x1a7] = '\0';
  }
  pcVar22[0x1a8] = -1;
  pcVar22[0x1a9] = -1;
  pcVar22[0x1aa] = -1;
  pcVar22[0x1ab] = -1;
  pcVar22[0x1ac] = -1;
  pcVar22[0x1ad] = -1;
  pcVar22[0x1ae] = -1;
  pcVar22[0x1af] = -1;
  pcVar22[0x1b0] = '\0';
  pcVar22[0x1b1] = '\0';
  FUN_180201958(&local_610);
  FUN_180201958(&local_630);
  local_648[0x150] = '\0';
  local_648[0x151] = '\0';
  local_648[0x152] = '\0';
  local_648[0x153] = '\0';
  local_648[0x154] = '\0';
  local_648[0x155] = '\0';
  local_648[0x156] = '\0';
  local_648[0x157] = -0x80;
  pcVar22[0x1b0] = (char)param_4[0x14];
  pcVar22[0x1b1] = (char)*param_4;
  local_408[0] = (longlong *)0x0;
  local_240 = param_1;
  local_238 = local_408;
  local_680 = &local_240;
  local_678 = local_358;
  local_688 = param_2;
  if ((*(char **)(param_1 + 0x100) != (char *)0x0) && (**(char **)(param_1 + 0x100) != '\0')) {
    FUN_18004f5f8(param_2 + 0x14,pcVar27);
    *(undefined1 *)(param_2 + 0x12) = 1;
    goto LAB_18004eb8e;
  }
  lVar13 = FUN_180044f60();
  DVar9 = *(DWORD *)(lVar13 + 0x4c);
  if (DVar9 == 0) {
    if (*(longlong *)(param_1 + 8) == 0) {
      pwVar23 = (wchar_t *)(param_1 + 0x10);
      local_6e8 = pwVar23;
      iVar8 = FUN_1803ca620(pwVar23);
      if (iVar8 != 0) {
                    /* WARNING: Subroutine does not return */
        FUN_1803c9880(5);
      }
      if (*(int *)(param_1 + 0x5c) == 0x7fffffff) {
        *(undefined4 *)(param_1 + 0x5c) = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
        FUN_1803c9880(6);
      }
      if (*(longlong *)(param_1 + 8) == 0) {
        FUN_18032e4e0(&local_348,param_1 + 0xd8,0xfde9);
        pppppuVar21 = &local_348;
        if (7 < uStack_330) {
          pppppuVar21 = local_348;
        }
        local_738 = (DWORD *)((ulonglong)local_738 & 0xffffffff00000000);
        lVar13 = WinHttpOpen(pppppuVar21,4,0);
        *(longlong *)(param_1 + 8) = lVar13;
        if (lVar13 == 0) {
          pppppuVar21 = &local_348;
          if (7 < uStack_330) {
            pppppuVar21 = local_348;
          }
          local_738 = (DWORD *)((ulonglong)local_738 & 0xffffffff00000000);
          lVar13 = WinHttpOpen(pppppuVar21,0,0,0);
          *(longlong *)(param_1 + 8) = lVar13;
          if (lVar13 != 0) goto LAB_18004ce31;
        }
        else {
LAB_18004ce31:
          local_368[0] = 0x2800;
          iVar8 = WinHttpSetOption(lVar13,0x54,local_368);
          if (iVar8 == 0) {
            local_360 = CONCAT44(local_360._4_4_,0x800);
            WinHttpSetOption(*(undefined8 *)(param_1 + 8),0x54,&local_360,4);
            if ((DAT_18078e690 != 0) && (2 < *(int *)(DAT_18078e690 + 8))) {
              lVar14 = FUN_18000c7ac(local_5a8,3,"Stove::PCSDK::WinHttpTransport::_initSession",
                                     0x1c5);
              FUN_18000c6b8(lVar14 + 0x30,
                            "[Restful] TLS1.3 secure-protocol option unavailable; fell back to TLS1.2 only"
                           );
              lVar13 = DAT_18078e690;
              for (puVar15 = *(undefined8 **)(DAT_18078e690 + 0x10);
                  puVar15 != *(undefined8 **)(lVar13 + 0x18); puVar15 = puVar15 + 1) {
                (**(code **)(*(longlong *)*puVar15 + 8))((longlong *)*puVar15,lVar14);
              }
              local_5a8[0] = plog::Record::vftable;
              FUN_180201764(local_458);
              FUN_180201958(local_478);
              FUN_1801a5008(local_4f0);
              local_4f0[0] = std::ios_base::vftable;
              FUN_1803ca030(local_4f0);
              param_3 = local_658;
            }
          }
          WinHttpSetStatusCallback(*(undefined8 *)(param_1 + 8),FUN_18004bdf8,0x100ff,0);
          local_738 = (DWORD *)CONCAT44(local_738._4_4_,*(int *)(param_1 + 0xd4) * 1000);
          WinHttpSetTimeouts(*(undefined8 *)(param_1 + 8),*(int *)(param_1 + 200) * 1000,
                             *(int *)(param_1 + 0xcc) * 1000,*(int *)(param_1 + 0xd0) * 1000);
        }
        FUN_180201764(&local_348);
      }
      FUN_1803ca6b0(pwVar23);
      pcVar27 = local_6d0;
    }
    if (*(longlong *)(param_1 + 8) != 0) {
      if (0 < *(longlong *)(param_3 + 0x16)) {
        local_738 = (DWORD *)CONCAT44(local_738._4_4_,param_3[0x16] * 1000);
        WinHttpSetTimeouts(*(longlong *)(param_1 + 8),*(int *)(param_1 + 200) * 1000,
                           *(int *)(param_1 + 0xcc) * 1000);
      }
      FUN_18032d6d0(local_260,param_3 + 2,0xfde9);
      local_718 = 3;
      FUN_180455320(local_3f4,0,100);
      local_3f8 = 0x68;
      uVar28 = CONCAT44(uStack_24c,local_250);
      if (uVar28 < 0x10001) {
        uVar16 = uVar28 * 2 | 1;
        uVar24 = 0x1000;
        if (0x1000 < uVar16) {
          uVar24 = uVar16;
        }
        local_280 = (wchar_t *)0x0;
        lStack_278 = 0;
        local_270 = 0;
        local_368[0] = local_368[0] & 0xffff0000;
        uVar16 = 0x200;
        if (0x200 < uVar28 + 1) {
          uVar16 = uVar28 + 1;
        }
        FUN_18016af44(&local_280,uVar16,local_368);
        local_298 = 0;
        lStack_290 = 0;
        local_288 = 0;
        local_368[0] = local_368[0] & 0xffff0000;
        FUN_18016af44(&local_298,uVar24,local_368);
        local_3e0 = local_280;
        local_3d8 = (undefined4)(lStack_278 - (longlong)local_280 >> 1);
        local_3b0 = local_298;
        local_3a8 = (undefined4)(lStack_290 - local_298 >> 1);
        pppppuVar21 = local_260;
        if (7 < local_248) {
          pppppuVar21 = local_260[0];
        }
        iVar8 = WinHttpCrackUrl(pppppuVar21,local_250,0,&local_3f8);
        if (iVar8 == 0) {
          DVar9 = GetLastError();
          pcVar22 = "WinHttpCrackUrl failed.";
LAB_18004d246:
          FUN_18004ee38(&local_688,pcVar22,DVar9,0);
        }
        else {
          local_6e8 = (wchar_t *)WinHttpConnect(*(undefined8 *)(param_1 + 8),local_3e0,local_3d4,0);
          if (local_6e8 == (wchar_t *)0x0) {
            DVar9 = GetLastError();
            pcVar22 = "WinHttpConnect failed.";
            goto LAB_18004d246;
          }
          local_388 = (undefined8 *****)0x0;
          uStack_380 = 0;
          local_378 = 0;
          uStack_370 = 0;
          local_6a8 = local_6e8;
          sVar17 = wcslen(local_3e0);
          FUN_1800184ac(&local_388,local_3e0,sVar17);
          pcVar18 = (char *)FUN_18032d980(&local_348,&local_388);
          if (pcVar2 != pcVar18) {
            FUN_180201958(pcVar2);
            uVar10 = *(undefined4 *)(pcVar18 + 4);
            uVar5 = *(undefined4 *)(pcVar18 + 8);
            uVar6 = *(undefined4 *)(pcVar18 + 0xc);
            *(undefined4 *)pcVar2 = *(undefined4 *)pcVar18;
            *(undefined4 *)(pcVar22 + 0x18c) = uVar10;
            *(undefined4 *)(pcVar22 + 400) = uVar5;
            *(undefined4 *)(pcVar22 + 0x194) = uVar6;
            uVar29 = *(undefined8 *)(pcVar18 + 0x18);
            *(undefined8 *)(pcVar22 + 0x198) = *(undefined8 *)(pcVar18 + 0x10);
            *(undefined8 *)(pcVar22 + 0x1a0) = uVar29;
            pcVar18[0x10] = '\0';
            pcVar18[0x11] = '\0';
            pcVar18[0x12] = '\0';
            pcVar18[0x13] = '\0';
            pcVar18[0x14] = '\0';
            pcVar18[0x15] = '\0';
            pcVar18[0x16] = '\0';
            pcVar18[0x17] = '\0';
            pcVar18[0x18] = '\x0f';
            pcVar18[0x19] = '\0';
            pcVar18[0x1a] = '\0';
            pcVar18[0x1b] = '\0';
            pcVar18[0x1c] = '\0';
            pcVar18[0x1d] = '\0';
            pcVar18[0x1e] = '\0';
            pcVar18[0x1f] = '\0';
            *pcVar18 = '\0';
          }
          FUN_180201958(&local_348);
          FUN_180201764(&local_388);
          iVar8 = *param_3;
          if (iVar8 == 0) {
            pwVar23 = L"GET";
LAB_18004d36f:
            uVar10 = 3;
          }
          else {
            if (iVar8 == 1) {
              pwVar23 = L"PUT";
              goto LAB_18004d36f;
            }
            if (iVar8 == 2) {
              uVar10 = 4;
              pwVar23 = L"POST";
            }
            else {
              if (iVar8 != 3) {
                local_360 = CONCAT44(local_360._4_4_,iVar8);
                local_6f8 = L"Unknown HTTP method: {}";
                local_6f0 = (undefined8 *****)0x17;
                uVar29 = FUN_18016aee8(local_6c8,&local_6f8,&local_360);
                FUN_1800073d4(&local_2e0,uVar29);
                    /* WARNING: Subroutine does not return */
                FUN_1803cdfd0(&local_2e0,&DAT_1806dee08);
              }
              uVar10 = 6;
              pwVar23 = L"DELETE";
            }
          }
          local_2c0 = (undefined8 *****)0x0;
          uStack_2b8 = 0;
          local_2b0 = 0;
          uStack_2a8 = 0;
          FUN_1800184ac(&local_2c0,pwVar23,uVar10);
          pwVar23 = local_6e8;
          uVar30 = 0x43;
          local_718 = 0x43;
          pppppuVar21 = &local_2c0;
          if (7 < uStack_2a8) {
            pppppuVar21 = local_2c0;
          }
          uVar10 = 0;
          if (local_3e4 == 2) {
            uVar10 = 0x800000;
          }
          local_728 = CONCAT44(local_728._4_4_,uVar10);
          local_730 = 0;
          local_738 = (undefined4 *)0x0;
          lVar13 = WinHttpOpenRequest(local_6e8,pppppuVar21,local_3b0,0);
          if (lVar13 == 0) {
            DVar9 = GetLastError();
            FUN_18004ee38(&local_688,"WinHttpOpenRequest failed.",DVar9,0);
            FUN_180201764(&local_2c0);
          }
          else {
            local_6e0 = (longlong *)0x0;
            plStack_6d8 = (longlong *)0x0;
            FUN_180010930(param_1 + 0x60,&local_6e0);
            plVar25 = local_6e0;
            LOCK();
            lVar14 = local_6e0[1];
            *(char *)(local_6e0 + 1) = '\x01';
            UNLOCK();
            if (((char)lVar14 == '\0') && (lVar14 = *local_6e0, *local_6e0 = 0, lVar14 != 0)) {
              WinHttpCloseHandle();
            }
            *plVar25 = lVar13;
            LOCK();
            *(undefined1 *)(plVar25 + 1) = 0;
            UNLOCK();
            local_408[0] = local_6e0;
            if (((*(char **)(local_240 + 0x100) == (char *)0x0) ||
                (**(char **)(local_240 + 0x100) == '\0')) &&
               ((*local_238 == (longlong *)0x0 || ((char)(*local_238)[1] == '\0')))) {
              lVar14 = FUN_180044f60();
              if (*(char *)(lVar14 + 0x48) == '\0') {
                if ((char)*local_6f8 == '\x01') {
                  FUN_180018460(&local_388,L"proxy fallback");
                  FUN_18004c4bc(lVar13,&local_388);
                }
                else {
                  if (((char)*local_6f8 != '\x02') || (*(longlong *)(local_6f8 + 0xc) == 0)) {
                    if (DAT_18078e740 == '\0') {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_118);
                      FUN_180018460(&local_388,
                                    L"[Restful] Proxy delegated to session AUTOMATIC_PROXY (request proxy untouched)"
                                   );
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                      FUN_18000d698(local_5a8);
                      DAT_18078e740 = '\x01';
                    }
                    goto LAB_18004e33a;
                  }
                  FUN_18032d6d0(&local_388,local_6f8 + 4,0xfde9);
                  uVar30 = 0x1043;
                  local_718 = 0x1043;
                  FUN_18004c72c(lVar13,&local_388);
                }
                FUN_180201764(&local_388);
              }
              else {
                lVar14 = *(longlong *)(param_1 + 0xf8);
                if (lVar14 != 0) {
                  local_6f8 = L"Stove::PCSDK::`anonymous-namespace\'::ResolveAndSetProxyForRequest";
                  local_6f0 = (undefined8 *****)0x41;
                  FUN_18000cae4(local_e8,&local_6f8,6);
                  local_6f8 = L"Stove::PCSDK::ProxyResolver::ResolveAndSetProxyForHandle";
                  local_6f0 = (undefined8 *****)0x38;
                  FUN_18000cae4(local_208,&local_6f8,6);
                  FUN_1801a2b2c(&local_360,lVar14 + 8);
                  if (*(char *)(lVar14 + 0x58) == '\0') {
                    FUN_180046aa4(lVar14);
                  }
                  local_300 = (wchar_t *)0x0;
                  pwStack_2f8 = (wchar_t *)0x0;
                  local_2f0 = 0;
                  FUN_18004778c(lVar14,&local_300,local_260);
                  local_6f8 = pwStack_2f8;
                  if (local_300 == pwStack_2f8) {
                    uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                    FUN_1801a430c(&local_388,"[ProxyResolver] No proxy configuration found");
                    FUN_18000dea4(uVar29,&local_388);
                    FUN_180201958(&local_388);
                    FUN_18000d698(local_5a8);
                    FUN_1801ff7c0(&local_300);
                    FUN_1803ca6b0(local_360);
                    FUN_18000ccc4(local_208);
                    iVar8 = 2;
                  }
                  else {
                    local_368[0] = 0;
                    pwVar23 = local_300;
                    do {
                      iVar8 = 0;
                      if (*(int *)pwVar23 == 0) {
                        local_2e0 = 1;
                        local_2d8 = (undefined8 *****)0x0;
                        uStack_2d0 = 0;
                        iVar8 = WinHttpSetOption(lVar13,0x26,&local_2e0);
                        if (iVar8 != 0) {
                          if (DAT_18078fc04 == '\0') {
                            uVar29 = FUN_18000d62c(local_5a8,4,local_1a8);
                            FUN_1801a430c(&local_388,
                                          "[ProxyResolver] Successfully set direct connection");
                            FUN_18000dea4(uVar29,&local_388);
                            FUN_180201958(&local_388);
                            FUN_18000d698(local_5a8);
                            DAT_18078fc04 = '\x01';
                          }
                          goto LAB_18004ddb8;
                        }
                        DVar9 = GetLastError();
                        local_368[0] = DVar9;
                        lVar14 = FUN_18000d62c(local_5a8,2,local_1a8);
                        local_5d8 = L"[ProxyResolver] Failed to set direct connection: {}";
                        local_5d0 = 0x33;
                        puVar19 = (undefined8 *)FUN_18016a9a0(&local_388,&local_5d8,local_368);
                        puVar15 = puVar19 + 2;
                        if (7 < (ulonglong)puVar19[3]) {
                          puVar19 = (undefined8 *)*puVar19;
                        }
                        FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                        FUN_180201764(&local_388);
                        FUN_18000d698(local_5a8);
                      }
                      else {
                        if (*(int *)pwVar23 == 3) {
                          lVar14 = FUN_18000d62c(local_5a8,4,local_1a8);
                          FUN_180018460(&local_388,
                                        L"[ProxyResolver] SOCKS5 not supported by WinHTTP, falling back to direct"
                                       );
                          pppppuVar21 = &local_388;
                          if (7 < uStack_370) {
                            pppppuVar21 = local_388;
                          }
                          FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                          FUN_180201764(&local_388);
                          FUN_18000d698(local_5a8);
                          local_2e0 = 1;
                          local_2d8 = (undefined8 *****)0x0;
                          uStack_2d0 = 0;
                          WinHttpSetOption(lVar13,0x26,&local_2e0);
LAB_18004ddb8:
                          FUN_1801ff7c0(&local_300);
                          FUN_1803ca6b0(local_360);
                          FUN_18000ccc4(local_208);
                          iVar8 = 1;
                          goto LAB_18004dde3;
                        }
                        uVar29 = FUN_180007254(local_6c8,pwVar23[0x14]);
                        uVar20 = FUN_180167bb0(local_5c8,pwVar23 + 4,&DAT_1805cdba0);
                        FUN_180166d84(&local_348,uVar20,uVar29);
                        FUN_180201764(local_5c8);
                        FUN_180201764(local_6c8);
                        local_2e0 = 3;
                        local_2d8 = &local_348;
                        if (7 < uStack_330) {
                          local_2d8 = local_348;
                        }
                        uStack_2d0 = 0;
                        iVar11 = WinHttpSetOption(lVar13,0x26,&local_2e0);
                        if (iVar11 != 0) {
                          lVar14 = FUN_18000d62c(local_5a8,4,local_1a8);
                          local_708 = L"[ProxyResolver] Successfully set proxy: {}";
                          local_700 = (wchar_t **)0x2a;
                          puVar19 = (undefined8 *)FUN_180167594(&local_388,&local_708,&local_348);
                          puVar15 = puVar19 + 2;
                          if (7 < (ulonglong)puVar19[3]) {
                            puVar19 = (undefined8 *)*puVar19;
                          }
                          FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                          FUN_180201764(&local_388);
                          FUN_18000d698(local_5a8);
                          FUN_180201764(&local_348);
                          FUN_1801ff7c0(&local_300);
                          FUN_1803ca6b0(local_360);
                          FUN_18000ccc4(local_208);
                          goto LAB_18004dde3;
                        }
                        DVar9 = GetLastError();
                        local_368[0] = DVar9;
                        lVar14 = FUN_18000d62c(local_5a8,2,local_1a8);
                        local_428 = &local_348;
                        if (7 < uStack_330) {
                          local_428 = local_348;
                        }
                        local_420 = local_338;
                        local_438 = 0xc000000000000000;
                        local_430 = 0x2000000000000010;
                        local_668 = (wchar_t *)0x2;
                        local_660 = &local_438;
                        local_698 = L"[ProxyResolver] Failed to set proxy {}: {}";
                        local_690 = (wchar_t **)0x2a;
                        local_418 = DVar9;
                        FUN_18016bd50(&local_388,&local_698,&local_668);
                        uVar30 = uVar30 | 0x400;
                        pppppuVar21 = &local_388;
                        if (7 < uStack_370) {
                          pppppuVar21 = local_388;
                        }
                        local_718 = uVar30;
                        FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                        FUN_180201764(&local_388);
                        FUN_18000d698(local_5a8);
                        if ((DVar9 - 0x2ee2 < 0x1c) &&
                           ((0x8000021U >> (DVar9 - 0x2ee2 & 0x1f) & 1) != 0)) {
                          lVar14 = FUN_18000d62c(local_5a8,3,local_1a8);
                          local_708 =
                          L"[ProxyResolver] Connection error for proxy {}, trying next...";
                          local_700 = (wchar_t **)0x3d;
                          puVar19 = (undefined8 *)FUN_180167594(&local_388,&local_708,&local_348);
                          puVar15 = puVar19 + 2;
                          if (7 < (ulonglong)puVar19[3]) {
                            puVar19 = (undefined8 *)*puVar19;
                          }
                          FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                          FUN_180201764(&local_388);
                          FUN_18000d698(local_5a8);
                        }
                        FUN_180201764(&local_348);
                      }
                      pwVar23 = pwVar23 + 0x18;
                    } while (pwVar23 != local_6f8);
                    uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                    FUN_1801a430c(&local_388,"[ProxyResolver] All proxy configurations failed");
                    FUN_18000dea4(uVar29,&local_388);
                    FUN_180201958(&local_388);
                    FUN_18000d698(local_5a8);
                    if (DVar9 == 6) {
                      uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                      FUN_1801a430c(&local_388,
                                    "[ProxyResolver] ERROR_INVALID_HANDLE: The handle is invalid");
                      FUN_18000dea4(uVar29,&local_388);
                      FUN_180201958(&local_388);
                    }
                    else if (DVar9 == 0x57) {
                      uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                      FUN_1801a430c(&local_388,
                                    "[ProxyResolver] ERROR_INVALID_PARAMETER: Invalid parameter in proxy info"
                                   );
                      FUN_18000dea4(uVar29,&local_388);
                      FUN_180201958(&local_388);
                    }
                    else if (DVar9 == 0x7a) {
                      uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                      FUN_1801a430c(&local_388,
                                    "[ProxyResolver] ERROR_INSUFFICIENT_BUFFER: Buffer size insufficient for proxy info"
                                   );
                      FUN_18000dea4(uVar29,&local_388);
                      FUN_180201958(&local_388);
                    }
                    else if (DVar9 == 0x2ef2) {
                      uVar29 = FUN_18000d62c(local_5a8,2,local_1a8);
                      FUN_1801a430c(&local_388,
                                    "[ProxyResolver] ERROR_WINHTTP_INCORRECT_HANDLE_TYPE: The handle type is incorrect for this operation"
                                   );
                      FUN_18000dea4(uVar29,&local_388);
                      FUN_180201958(&local_388);
                    }
                    else {
                      lVar14 = FUN_18000d62c(local_5a8,2,local_1a8);
                      if (DVar9 == 0x2efd) {
                        FUN_1801a430c(&local_388,
                                      "[ProxyResolver] ERROR_WINHTTP_CANNOT_CONNECT: Cannot connect to proxy"
                                     );
                        FUN_18000dea4(lVar14,&local_388);
                        FUN_180201958(&local_388);
                        FUN_18000d698(local_5a8);
                        FUN_1801ff7c0(&local_300);
                        FUN_1803ca6b0(local_360);
                        FUN_18000ccc4(local_208);
                        iVar8 = 3;
                        goto LAB_18004dde3;
                      }
                      local_708 = L"[ProxyResolver] Unknown error occurred: {}";
                      local_700 = (wchar_t **)0x2a;
                      puVar19 = (undefined8 *)FUN_18016a9a0(local_6c8,&local_708,local_368);
                      puVar15 = puVar19 + 2;
                      if (7 < (ulonglong)puVar19[3]) {
                        puVar19 = (undefined8 *)*puVar19;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                      FUN_180201764(local_6c8);
                    }
                    FUN_18000d698(local_5a8);
                    FUN_1801ff7c0(&local_300);
                    FUN_1803ca6b0(local_360);
                    FUN_18000ccc4(local_208);
                    iVar8 = 4;
                  }
LAB_18004dde3:
                  if (iVar8 == 0) {
                    if (DAT_18078e688 == '\0') {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_88);
                      FUN_180018460(&local_388,L"Successfully set proxy configuration for request");
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
LAB_18004e0c4:
                      FUN_18000d698(local_5a8);
                      DAT_18078e688 = '\x01';
                    }
                  }
                  else if (iVar8 == 1) {
                    if (DAT_18078e688 == '\0') {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_88);
                      FUN_180018460(&local_388,L"Successfully set direct connection for request");
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                      goto LAB_18004e0c4;
                    }
                  }
                  else {
                    if (iVar8 == 2) {
                      lVar14 = FUN_18000d62c(local_5a8,3,local_88);
                      FUN_180018460(&local_388,
                                    L"No proxy configuration found, falling back to direct connection"
                                   );
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                      FUN_18000d698(local_5a8);
                      FUN_180018460(&local_388,L"proxy not found");
                      FUN_18004c4bc(lVar13,&local_388);
                    }
                    else if (iVar8 == 3) {
                      lVar14 = FUN_18000d62c(local_5a8,3,local_88);
                      FUN_180018460(&local_388,
                                    L"Cannot connect through proxy, attempting direct connection fallback"
                                   );
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                      FUN_18000d698(local_5a8);
                      FUN_180018460(&local_388,L"proxy connection failed");
                      FUN_18004c4bc(lVar13,&local_388);
                    }
                    else {
                      if (iVar8 != 4) goto LAB_18004e0d7;
                      lVar14 = FUN_18000d62c(local_5a8,2,local_88);
                      FUN_180018460(&local_388,
                                    L"Fatal error in proxy resolution, attempting direct connection"
                                   );
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                      FUN_18000d698(local_5a8);
                      FUN_180018460(&local_388,L"fatal error fallback");
                      FUN_18004c4bc(lVar13,&local_388);
                    }
                    FUN_180201764(&local_388);
                  }
LAB_18004e0d7:
                  lVar14 = FUN_180044f60();
                  if (*(char *)(lVar14 + 0x48) != '\0') {
                    local_360 = CONCAT44(local_360._4_4_,0x3300);
                    iVar8 = WinHttpSetOption(lVar13,0x1f,&local_360);
                    if (iVar8 == 0) {
                      lVar14 = FUN_18000d62c(local_5a8,2,local_88);
                      DVar9 = GetLastError();
                      local_6f0 = (undefined8 *****)CONCAT44(local_6f0._4_4_,DVar9);
                      local_6f8 = (wchar_t *)0x2000000000000000;
                      local_708 = (wchar_t *)0x1;
                      local_700 = &local_6f8;
                      local_698 = L"Can not set WINHTTP_OPTION_SECURITY_FLAGS on request: {}";
                      local_690 = (wchar_t **)0x38;
                      FUN_18016bd50(&local_388,&local_698,&local_708);
                      uVar30 = uVar30 | 0x800;
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      local_718 = uVar30;
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                    }
                    else {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_88);
                      FUN_180018460(&local_388,L"Set WINHTTP_OPTION_SECURITY_FLAGS on request");
                      pppppuVar21 = &local_388;
                      if (7 < uStack_370) {
                        pppppuVar21 = local_388;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                      FUN_180201764(&local_388);
                    }
                    FUN_18000d698(local_5a8);
                  }
                  FUN_18000ccc4(local_e8);
                }
              }
LAB_18004e33a:
              piVar3 = local_658;
              uStack_318 = 0;
              local_310 = 0;
              local_308 = 7;
              local_320 = (undefined8 *****)0x0;
              plVar25 = (longlong *)**(longlong **)(local_658 + 10);
              if (*(char *)(**(longlong **)(local_658 + 10) + 0x19) == '\0') {
                do {
                  FUN_18032d6d0(&local_348,plVar25 + 8,0xfde9);
                  local_718 = uVar30 | 0x10;
                  FUN_18032d6d0(&local_388,plVar25 + 4,0xfde9);
                  uVar30 = uVar30 | 0x30;
                  local_718 = uVar30;
                  uVar29 = FUN_180167c18(&local_2e0,&local_388,&DAT_1805cdba0);
                  uVar29 = FUN_180166d84(local_5c8,uVar29,&local_348);
                  puVar19 = (undefined8 *)FUN_180167c18(local_6c8,uVar29,&DAT_1805cf5fc);
                  puVar15 = puVar19 + 2;
                  if (7 < (ulonglong)puVar19[3]) {
                    puVar19 = (undefined8 *)*puVar19;
                  }
                  FUN_1801a9e44(&local_320,puVar19,*puVar15);
                  FUN_180201764(local_6c8);
                  FUN_180201764(local_5c8);
                  FUN_180201764(&local_2e0);
                  FUN_180201764(&local_388);
                  FUN_180201764(&local_348);
                  plVar26 = (longlong *)plVar25[2];
                  if (*(char *)((longlong)plVar26 + 0x19) == '\0') {
                    lVar14 = *plVar26;
                    while (*(char *)(lVar14 + 0x19) == '\0') {
                      plVar26 = (longlong *)*plVar26;
                      lVar14 = *plVar26;
                    }
                  }
                  else {
                    plVar7 = (longlong *)plVar25[1];
                    while ((plVar26 = plVar7, *(char *)((longlong)plVar26 + 0x19) == '\0' &&
                           (plVar25 == (longlong *)plVar26[2]))) {
                      plVar7 = (longlong *)plVar26[1];
                      plVar25 = plVar26;
                    }
                  }
                  plVar25 = plVar26;
                } while (*(char *)((longlong)plVar26 + 0x19) == '\0');
                if (local_310 == 0) goto LAB_18004e50a;
                if (local_310 < local_308) {
                  pppppuVar21 = &local_320;
                  if (7 < local_308) {
                    pppppuVar21 = local_320;
                  }
                  lVar14 = local_310 * 2;
                  local_310 = local_310 + 1;
                  *(undefined4 *)((longlong)pppppuVar21 + lVar14) = 0;
                }
                else {
                  FUN_1801d21e8(&local_320,1,local_358[0]);
                }
                if (local_310 == 0) goto LAB_18004e50a;
                pppppuVar21 = &local_320;
                if (7 < local_308) {
                  pppppuVar21 = local_320;
                }
              }
              else {
LAB_18004e50a:
                pppppuVar21 = (undefined8 *****)0x0;
              }
              plVar25 = (longlong *)0x0;
              iVar8 = piVar3[0x12];
              if ((*(longlong *)(piVar3 + 0x12) != 0) &&
                 (plVar25 = (longlong *)(piVar3 + 0xe), 0xf < *(ulonglong *)(piVar3 + 0x14))) {
                plVar25 = (longlong *)*plVar25;
              }
              local_648[0x158] = '\0';
              local_648[0x159] = '\0';
              local_648[0x15a] = '\0';
              local_648[0x15b] = '\0';
              local_728 = 0;
              local_730 = CONCAT44(local_730._4_4_,iVar8);
              local_738 = (DWORD *)CONCAT44(local_738._4_4_,iVar8);
              iVar8 = WinHttpSendRequest(lVar13,pppppuVar21,0xffffffff,plVar25);
              if (iVar8 == 0) {
                DVar9 = GetLastError();
                pcVar22 = "WinHttpSendRequest failed.";
LAB_18004e562:
                FUN_18004ee38(&local_688,pcVar22,DVar9,0);
              }
              else {
                iVar8 = WinHttpReceiveResponse(lVar13,0);
                if (iVar8 == 0) {
                  DVar9 = GetLastError();
                  pcVar22 = "WinHttpReceiveResponse failed.";
                  goto LAB_18004e562;
                }
                local_368[0] = 0;
                local_730 = 0;
                local_738 = local_368;
                WinHttpQueryHeaders(lVar13,0x16,0);
                DVar9 = GetLastError();
                if (DVar9 == 0x7a) {
                  local_348 = (undefined8 *****)0x0;
                  uStack_340 = 0;
                  local_338 = 0;
                  uStack_330 = 0;
                  FUN_1801d2348(&local_348,0,local_368[0] >> 1);
                  pppppuVar21 = &local_348;
                  if (7 < uStack_330) {
                    pppppuVar21 = local_348;
                  }
                  local_730 = 0;
                  local_738 = local_368;
                  iVar8 = WinHttpQueryHeaders(lVar13,0x16,0,pppppuVar21);
                  if (iVar8 != 0) {
                    lVar14 = FUN_1801a3c2c(&local_348,&DAT_1805cf5fc);
                    while (lVar14 != -1) {
                      FUN_1801a3958(&local_348,&local_388,0,lVar14);
                      lVar14 = FUN_1801a3c2c(&local_388,&DAT_1805c47f4);
                      if (lVar14 != -1) {
                        FUN_1801a3958(&local_388,&local_300,0,lVar14);
                        FUN_1801a3958(&local_388,&local_2e0,lVar14 + 2,0xffffffffffffffff);
                        uVar29 = FUN_18032e2c0(local_5c8,&local_2e0);
                        uVar20 = FUN_18032e2c0(local_6c8,&local_300);
                        uVar20 = FUN_1801a1860(param_2 + 10,uVar20);
                        FUN_1801a42c0(uVar20,uVar29);
                        FUN_180201958(local_6c8);
                        FUN_180201958(local_5c8);
                        FUN_180201764(&local_2e0);
                        FUN_180201764(&local_300);
                      }
                      FUN_1801a3e54(&local_348,0);
                      FUN_180201764(&local_388);
                      lVar14 = FUN_1801a3c2c(&local_348,&DAT_1805cf5fc);
                    }
                  }
                  FUN_180201764(&local_348);
                }
                uVar28 = 0;
                local_354 = 0;
                local_328 = 0;
                uStack_228 = 0;
                local_220 = _DAT_1806370c0;
                uStack_218 = _UNK_1806370c8;
                local_230 = 0;
                local_350[0] = 0;
                local_2a0[0] = 4;
                local_730 = 0;
                local_738 = local_2a0;
                iVar8 = WinHttpQueryHeaders(lVar13,0x20000005,0,local_350);
                if (iVar8 != 0) {
                  lVar14 = FUN_18000d62c(local_5a8,4,local_118);
                  local_708 = L"Expected Content-Length: {}";
                  local_700 = (wchar_t **)0x1b;
                  puVar19 = (undefined8 *)FUN_18016a9a0(local_6c8,&local_708,local_350);
                  puVar15 = puVar19 + 2;
                  if (7 < (ulonglong)puVar19[3]) {
                    puVar19 = (undefined8 *)*puVar19;
                  }
                  FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                  FUN_180201764(local_6c8);
                  FUN_18000d698(local_5a8);
                  FUN_1801a3fec(&local_230,local_350[0]);
                }
                local_360 = 0;
                local_354 = 0;
                iVar11 = WinHttpQueryDataAvailable(lVar13,&local_354);
                while (iVar11 != 0) {
                  if (local_354 == 0) {
                    if (iVar8 == 0) {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_118);
                      local_708 = L"Response read complete (no Content-Length header): {} bytes";
                      local_700 = (wchar_t **)0x3b;
                      puVar19 = (undefined8 *)FUN_1801686f0(local_6c8,&local_708,&local_360);
                      puVar15 = puVar19 + 2;
                      if (7 < (ulonglong)puVar19[3]) {
                        puVar19 = (undefined8 *)*puVar19;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                      FUN_180201764(local_6c8);
                    }
                    else if (uVar28 == local_350[0]) {
                      lVar14 = FUN_18000d62c(local_5a8,4,local_118);
                      local_708 = L"Successfully read complete response: {} bytes";
                      local_700 = (wchar_t **)0x2d;
                      puVar19 = (undefined8 *)FUN_1801686f0(local_6c8,&local_708,&local_360);
                      puVar15 = puVar19 + 2;
                      if (7 < (ulonglong)puVar19[3]) {
                        puVar19 = (undefined8 *)*puVar19;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                      FUN_180201764(local_6c8);
                    }
                    else {
                      lVar14 = FUN_18000d62c(local_5a8,3,local_118);
                      local_708 = L"Content-Length mismatch! Expected: {}, Actual: {}";
                      local_700 = (wchar_t **)0x31;
                      puVar19 = (undefined8 *)
                                FUN_18016b014(local_6c8,&local_708,local_350,&local_360);
                      puVar15 = puVar19 + 2;
                      if (7 < (ulonglong)puVar19[3]) {
                        puVar19 = (undefined8 *)*puVar19;
                      }
                      FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                      FUN_180201764(local_6c8);
                    }
                    FUN_18000d698(local_5a8);
                    FUN_1801a42c0(param_2 + 2,&local_230);
                    local_324 = 0;
                    local_268[0] = 4;
                    local_730 = 0;
                    local_738 = local_268;
                    iVar8 = WinHttpQueryHeaders(lVar13,0x20000013,0,&local_324);
                    if (iVar8 == 0) {
                      DVar9 = GetLastError();
                      pcVar22 = "WinHttpQueryHeaders failed.";
                      goto LAB_18004eaef;
                    }
                    FUN_18004f5f8(param_2 + 0x14,local_6d0);
                    *param_2 = local_324;
                    goto LAB_18004eaff;
                  }
                  uVar12 = local_354;
                  if (0x100000 < local_354) {
                    uVar12 = 0x100000;
                  }
                  local_300 = (wchar_t *)0x0;
                  pwStack_2f8 = (wchar_t *)0x0;
                  local_2f0 = 0;
                  FUN_1801a3624(&local_300,uVar12);
                  iVar11 = WinHttpReadData(lVar13,local_300,uVar12,&local_328);
                  if (iVar11 == 0) {
                    DVar9 = GetLastError();
                    FUN_18004ee38(&local_688,"WinHttpReadData failed.",DVar9,0);
                    FUN_18019e894(&local_300);
                    goto LAB_18004eaff;
                  }
                  if (local_328 != 0) {
                    FUN_1801d2514(&local_230,local_300,local_328);
                    uVar28 = uVar28 + local_328;
                    local_360 = uVar28;
                    lVar14 = FUN_18000d62c(local_5a8,6,local_118);
                    local_708 = L"Read chunk: {} bytes, Total: {} bytes";
                    local_700 = (wchar_t **)0x25;
                    puVar19 = (undefined8 *)
                              FUN_18016b014(local_6c8,&local_708,&local_328,&local_360);
                    puVar15 = puVar19 + 2;
                    if (7 < (ulonglong)puVar19[3]) {
                      puVar19 = (undefined8 *)*puVar19;
                    }
                    FUN_1801aa10c(lVar14 + 0x38,puVar19,*puVar15);
                    FUN_180201764(local_6c8);
                    FUN_18000d698(local_5a8);
                  }
                  if ((uVar28 != 0) &&
                     (auVar4._8_8_ = 0, auVar4._0_8_ = uVar28,
                     lVar14 = SUB168(ZEXT816(0x47ae147ae147ae15) * auVar4,8),
                     uVar28 == ((uVar28 - lVar14 >> 1) + lVar14 >> 0x10) * 0x19000)) {
                    lVar14 = FUN_18000d62c(local_5a8,4,local_118);
                    local_6f0 = (undefined8 *****)(uVar28 >> 10);
                    local_6f8 = (wchar_t *)0x4000000000000000;
                    local_698 = (wchar_t *)0x1;
                    local_690 = &local_6f8;
                    local_668 = L"Downloaded {} KB so far...";
                    local_660 = (undefined8 *)0x1a;
                    FUN_18016bd50(&local_388,&local_668,&local_698);
                    uVar30 = uVar30 | 0x80;
                    pppppuVar21 = &local_388;
                    if (7 < uStack_370) {
                      pppppuVar21 = local_388;
                    }
                    local_718 = uVar30;
                    FUN_1801aa10c(lVar14 + 0x38,pppppuVar21,local_378);
                    FUN_180201764(&local_388);
                    FUN_18000d698(local_5a8);
                  }
                  FUN_18019e894(&local_300);
                  local_354 = 0;
                  iVar11 = WinHttpQueryDataAvailable(lVar13,&local_354);
                }
                DVar9 = GetLastError();
                pcVar22 = "WinHttpQueryDataAvailable failed.";
LAB_18004eaef:
                FUN_18004ee38(&local_688,pcVar22,DVar9,0);
LAB_18004eaff:
                FUN_180201958(&local_230);
              }
              FUN_180201764(&local_320);
            }
            else {
              FUN_18004f5f8(param_2 + 0x14,pcVar27);
              *(undefined1 *)(param_2 + 0x12) = 1;
            }
            plVar25 = plStack_6d8;
            if (plStack_6d8 != (longlong *)0x0) {
              LOCK();
              plVar26 = plStack_6d8 + 1;
              lVar13 = *plVar26;
              *(int *)plVar26 = (int)*plVar26 + -1;
              UNLOCK();
              if ((int)lVar13 == 1) {
                (**(code **)*plStack_6d8)(plStack_6d8);
                LOCK();
                piVar3 = (int *)((longlong)plVar25 + 0xc);
                iVar8 = *piVar3;
                *piVar3 = *piVar3 + -1;
                UNLOCK();
                if (iVar8 == 1) {
                  (**(code **)(*plVar25 + 8))(plVar25);
                }
              }
            }
            FUN_180201764(&local_2c0);
            pwVar23 = local_6e8;
          }
          WinHttpCloseHandle(pwVar23);
        }
        FUN_1801a2c38(&local_298);
        FUN_1801a2c38(&local_280);
      }
      else {
        FUN_18004f5f8(param_2 + 0x14,pcVar27);
        local_388 = (undefined8 *****)0x4000000000000000;
        uStack_370 = 0x10000;
        uStack_380 = 0x4000000000000008;
        local_6f8 = (wchar_t *)0x2;
        local_6f0 = &local_388;
        local_648 = "URL too long: {} characters (max: {})";
        local_640 = 0x25;
        local_378 = uVar28;
        FUN_1801abb90(&local_348,&local_648,&local_6f8);
        puVar15 = (undefined8 *)FUN_1800074a8(&local_2e0,&local_348);
        local_6a8 = (wchar_t *)0x0;
        uStack_6a0 = 0;
        FUN_180396c60(&local_6a8);
        FUN_1803c8100(&local_6a8,puVar15,&DAT_1806deba8);
        *puVar15 = std::exception::vftable;
        FUN_1803cce80(puVar15 + 1);
        FUN_1803c8030(param_2 + 0xe,&local_6a8);
        FUN_1803c7910(&local_6a8);
        FUN_180201958(&local_348);
      }
      FUN_180201764(local_260);
      goto LAB_18004eb8e;
    }
    DVar9 = GetLastError();
    uVar29 = 7;
    pcVar22 = "WinHttpOpen failed.";
  }
  else {
    uVar29 = 0;
    pcVar22 = "Injected failure (test).";
  }
  FUN_18004ee38(&local_688,pcVar22,DVar9,uVar29);
LAB_18004eb8e:
  FUN_18000ccc4(local_178);
  return param_2;
}


```

## FUN_1803372d0 @ 1803372d0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 *
FUN_1803372d0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,PUCHAR param_4,ULONG param_5
             ,undefined8 *param_6,undefined8 param_7,PUCHAR param_8,ULONG param_9)

{
  PUCHAR pUVar1;
  code *pcVar2;
  PUCHAR pUVar3;
  NTSTATUS NVar4;
  longlong lVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  ulonglong uVar8;
  PUCHAR pUVar9;
  undefined8 uStackY_100;
  undefined1 auStackY_f8 [8];
  undefined1 auStackY_f0 [24];
  BCRYPT_ALG_HANDLE local_a0;
  BCRYPT_KEY_HANDLE local_98;
  ULONG local_90;
  ULONG local_8c;
  PUCHAR local_88;
  PUCHAR pUStack_80;
  PUCHAR local_78;
  ULONG local_70 [2];
  PUCHAR local_68;
  undefined8 uStack_60;
  longlong local_58;
  ULONG local_50 [2];
  undefined8 local_48;
  undefined8 uStack_40;
  ulonglong local_38;

  local_38 = DAT_1806efbc0 ^ (ulonglong)auStackY_f8;
  local_68 = (PUCHAR)0x0;
  uStack_60 = 0;
  local_58 = 0;
  local_a0 = (BCRYPT_HANDLE)0x0;
  local_98 = (BCRYPT_KEY_HANDLE)0x0;
  NVar4 = BCryptOpenAlgorithmProvider(&local_a0,L"AES",(LPCWSTR)0x0,0);
  if ((-1 < NVar4) &&
     (NVar4 = BCryptSetProperty(local_a0,L"ChainingMode",(PUCHAR)L"ChainingModeCBC",0x20,0),
     -1 < NVar4)) {
    local_90 = 0;
    local_50[0] = 0;
    NVar4 = BCryptGetProperty(local_a0,L"ObjectLength",(PUCHAR)&local_90,4,local_50,0);
    if (-1 < NVar4) {
      FUN_18033a970(&local_68,local_90);
      NVar4 = BCryptGenerateSymmetricKey(local_a0,&local_98,local_68,local_90,param_4,param_5,0);
      if (-1 < NVar4) {
        local_48 = 0;
        uStack_40 = 0;
        if (param_6 != (undefined8 *)0x0) {
          local_48 = *param_6;
          uStack_40 = param_6[1];
        }
        local_8c = 0;
        pUVar9 = (PUCHAR)&local_48;
        if (param_6 == (undefined8 *)0x0) {
          pUVar9 = (PUCHAR)0x0;
        }
        NVar4 = BCryptDecrypt(local_98,param_8,param_9,(void *)0x0,pUVar9,0x10,(PUCHAR)0x0,0,
                              &local_8c,1);
        if (-1 < NVar4) {
          uVar8 = (ulonglong)local_8c;
          local_88 = (PUCHAR)0x0;
          pUStack_80 = (PUCHAR)0x0;
          local_78 = (PUCHAR)0x0;
          if (local_8c == 0) {
LAB_1803374b5:
            if (param_6 != (undefined8 *)0x0) {
              local_48 = *param_6;
              uStack_40 = param_6[1];
            }
            local_70[0] = 0;
            NVar4 = BCryptDecrypt(local_98,param_8,param_9,(void *)0x0,pUVar9,0x10,local_88,local_8c
                                  ,local_70,1);
            puVar7 = auStackY_f8;
            puVar6 = auStackY_f8;
            if (-1 < NVar4) {
              FUN_18033a970(&local_88,local_70[0]);
              pUVar3 = local_78;
              pUVar1 = pUStack_80;
              pUVar9 = local_88;
              puVar7 = auStackY_f8;
              local_78 = (PUCHAR)0x0;
              pUStack_80 = (PUCHAR)0x0;
              local_88 = (PUCHAR)0x0;
              *param_1 = pUVar9;
              param_1[1] = pUVar1;
              param_1[2] = pUVar3;
              goto LAB_1803375a0;
            }
            *param_1 = 0;
            param_1[1] = 0;
            param_1[2] = 0;
            if (local_88 == (PUCHAR)0x0) goto LAB_1803375a0;
            pUVar9 = local_88;
            if ((ulonglong)((longlong)local_78 - (longlong)local_88) < 0x1000) goto LAB_18033754e;
            pUVar9 = *(PUCHAR *)(local_88 + -8);
            puVar7 = auStackY_f8;
            if ((PUCHAR)0x1f < local_88 + (-8 - (longlong)pUVar9)) goto LAB_180337547;
          }
          else {
            if ((ulonglong)local_8c < 0x1000) {
              local_88 = (PUCHAR)FUN_1803cb150();
LAB_180337493:
              pUVar1 = local_88 + uVar8;
              local_78 = pUVar1;
              FUN_180455320(local_88,0,uVar8);
              pUStack_80 = pUVar1;
              goto LAB_1803374b5;
            }
            if ((ulonglong)local_8c + 0x27 <= uVar8) {
                    /* WARNING: Subroutine does not return */
              FUN_180006de0();
            }
            lVar5 = FUN_1803cb150();
            if (lVar5 != 0) {
              local_88 = (PUCHAR)(lVar5 + 0x27U & 0xffffffffffffffe0);
              *(longlong *)(local_88 + -8) = lVar5;
              goto LAB_180337493;
            }
LAB_180337547:
            pcVar2 = (code *)swi(0x29);
            pUVar9 = (PUCHAR)(*pcVar2)(5);
            puVar6 = auStackY_f0;
LAB_18033754e:
            puVar7 = puVar6;
          }
          *(undefined8 *)(puVar7 + -8) = 0x180337556;
          free(pUVar9);
          local_88 = (PUCHAR)0x0;
          pUStack_80 = (PUCHAR)0x0;
          local_78 = (PUCHAR)0x0;
          goto LAB_1803375a0;
        }
      }
    }
  }
  puVar7 = auStackY_f8;
  param_1[2] = 0;
  param_1[1] = 0;
  *param_1 = 0;
LAB_1803375a0:
  if (local_98 != (BCRYPT_KEY_HANDLE)0x0) {
    *(undefined8 *)(puVar7 + -8) = 0x1803375af;
    BCryptDestroyKey(local_98);
  }
  if (local_a0 != (BCRYPT_ALG_HANDLE)0x0) {
    *(undefined8 *)(puVar7 + -8) = 0x1803375c1;
    BCryptCloseAlgorithmProvider(local_a0,0);
  }
  if (local_68 != (PUCHAR)0x0) {
    pUVar9 = local_68;
    if ((0xfff < (ulonglong)(local_58 - (longlong)local_68)) &&
       (pUVar9 = *(PUCHAR *)(local_68 + -8), (PUCHAR)0x1f < local_68 + (-8 - (longlong)pUVar9))) {
      pcVar2 = (code *)swi(0x29);
      pUVar9 = (PUCHAR)(*pcVar2)(5);
      puVar7 = puVar7 + 8;
    }
    *(undefined8 *)(puVar7 + -8) = 0x180337601;
    free(pUVar9);
  }
  *(undefined8 *)(puVar7 + -8) = 0x180337610;
  return param_1;
}


```

## FUN_180336f60 @ 180336f60

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 *
FUN_180336f60(undefined8 *param_1,undefined8 param_2,undefined8 param_3,PUCHAR param_4,
             undefined8 param_5,undefined8 *param_6,undefined8 param_7,PUCHAR param_8,ULONG param_9)

{
  PUCHAR pUVar1;
  code *pcVar2;
  PUCHAR pUVar3;
  NTSTATUS NVar4;
  longlong lVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  ulonglong uVar8;
  PUCHAR pUVar9;
  undefined8 uStackY_100;
  undefined1 auStackY_f8 [8];
  undefined1 auStackY_f0 [24];
  BCRYPT_ALG_HANDLE local_a0;
  BCRYPT_KEY_HANDLE local_98;
  ULONG local_90;
  ULONG local_8c;
  PUCHAR local_88;
  PUCHAR pUStack_80;
  PUCHAR local_78;
  ULONG local_70 [2];
  PUCHAR local_68;
  undefined8 uStack_60;
  longlong local_58;
  ULONG local_50 [2];
  undefined8 local_48;
  undefined8 uStack_40;
  ulonglong local_38;

  local_38 = DAT_1806efbc0 ^ (ulonglong)auStackY_f8;
  local_68 = (PUCHAR)0x0;
  uStack_60 = 0;
  local_58 = 0;
  local_a0 = (BCRYPT_HANDLE)0x0;
  local_98 = (BCRYPT_KEY_HANDLE)0x0;
  NVar4 = BCryptOpenAlgorithmProvider(&local_a0,L"AES",(LPCWSTR)0x0,0);
  if ((-1 < NVar4) &&
     (NVar4 = BCryptSetProperty(local_a0,L"ChainingMode",(PUCHAR)L"ChainingModeCBC",0x20,0),
     -1 < NVar4)) {
    local_90 = 0;
    local_50[0] = 0;
    NVar4 = BCryptGetProperty(local_a0,L"ObjectLength",(PUCHAR)&local_90,4,local_50,0);
    if (-1 < NVar4) {
      FUN_18033a970(&local_68,local_90);
      NVar4 = BCryptGenerateSymmetricKey(local_a0,&local_98,local_68,local_90,param_4,0x20,0);
      if (-1 < NVar4) {
        local_48 = 0;
        uStack_40 = 0;
        if (param_6 != (undefined8 *)0x0) {
          local_48 = *param_6;
          uStack_40 = param_6[1];
        }
        local_8c = 0;
        pUVar9 = (PUCHAR)&local_48;
        if (param_6 == (undefined8 *)0x0) {
          pUVar9 = (PUCHAR)0x0;
        }
        NVar4 = BCryptEncrypt(local_98,param_8,param_9,(void *)0x0,pUVar9,0x10,(PUCHAR)0x0,0,
                              &local_8c,1);
        if (-1 < NVar4) {
          uVar8 = (ulonglong)local_8c;
          local_88 = (PUCHAR)0x0;
          pUStack_80 = (PUCHAR)0x0;
          local_78 = (PUCHAR)0x0;
          if (local_8c == 0) {
LAB_180337146:
            if (param_6 != (undefined8 *)0x0) {
              local_48 = *param_6;
              uStack_40 = param_6[1];
            }
            local_70[0] = 0;
            NVar4 = BCryptEncrypt(local_98,param_8,param_9,(void *)0x0,pUVar9,0x10,local_88,local_8c
                                  ,local_70,1);
            puVar7 = auStackY_f8;
            puVar6 = auStackY_f8;
            if (-1 < NVar4) {
              FUN_18033a970(&local_88,local_70[0]);
              pUVar3 = local_78;
              pUVar1 = pUStack_80;
              pUVar9 = local_88;
              puVar7 = auStackY_f8;
              local_78 = (PUCHAR)0x0;
              pUStack_80 = (PUCHAR)0x0;
              local_88 = (PUCHAR)0x0;
              *param_1 = pUVar9;
              param_1[1] = pUVar1;
              param_1[2] = pUVar3;
              goto LAB_180337231;
            }
            *param_1 = 0;
            param_1[1] = 0;
            param_1[2] = 0;
            if (local_88 == (PUCHAR)0x0) goto LAB_180337231;
            pUVar9 = local_88;
            if ((ulonglong)((longlong)local_78 - (longlong)local_88) < 0x1000) goto LAB_1803371df;
            pUVar9 = *(PUCHAR *)(local_88 + -8);
            puVar7 = auStackY_f8;
            if ((PUCHAR)0x1f < local_88 + (-8 - (longlong)pUVar9)) goto LAB_1803371d8;
          }
          else {
            if ((ulonglong)local_8c < 0x1000) {
              local_88 = (PUCHAR)FUN_1803cb150();
LAB_180337124:
              pUVar1 = local_88 + uVar8;
              local_78 = pUVar1;
              FUN_180455320(local_88,0,uVar8);
              pUStack_80 = pUVar1;
              goto LAB_180337146;
            }
            if ((ulonglong)local_8c + 0x27 <= uVar8) {
                    /* WARNING: Subroutine does not return */
              FUN_180006de0();
            }
            lVar5 = FUN_1803cb150();
            if (lVar5 != 0) {
              local_88 = (PUCHAR)(lVar5 + 0x27U & 0xffffffffffffffe0);
              *(longlong *)(local_88 + -8) = lVar5;
              goto LAB_180337124;
            }
LAB_1803371d8:
            pcVar2 = (code *)swi(0x29);
            pUVar9 = (PUCHAR)(*pcVar2)(5);
            puVar6 = auStackY_f0;
LAB_1803371df:
            puVar7 = puVar6;
          }
          *(undefined8 *)(puVar7 + -8) = 0x1803371e7;
          free(pUVar9);
          local_88 = (PUCHAR)0x0;
          pUStack_80 = (PUCHAR)0x0;
          local_78 = (PUCHAR)0x0;
          goto LAB_180337231;
        }
      }
    }
  }
  puVar7 = auStackY_f8;
  param_1[2] = 0;
  param_1[1] = 0;
  *param_1 = 0;
LAB_180337231:
  if (local_98 != (BCRYPT_KEY_HANDLE)0x0) {
    *(undefined8 *)(puVar7 + -8) = 0x180337240;
    BCryptDestroyKey(local_98);
  }
  if (local_a0 != (BCRYPT_ALG_HANDLE)0x0) {
    *(undefined8 *)(puVar7 + -8) = 0x180337252;
    BCryptCloseAlgorithmProvider(local_a0,0);
  }
  if (local_68 != (PUCHAR)0x0) {
    pUVar9 = local_68;
    if ((0xfff < (ulonglong)(local_58 - (longlong)local_68)) &&
       (pUVar9 = *(PUCHAR *)(local_68 + -8), (PUCHAR)0x1f < local_68 + (-8 - (longlong)pUVar9))) {
      pcVar2 = (code *)swi(0x29);
      pUVar9 = (PUCHAR)(*pcVar2)(5);
      puVar7 = puVar7 + 8;
    }
    *(undefined8 *)(puVar7 + -8) = 0x180337292;
    free(pUVar9);
  }
  *(undefined8 *)(puVar7 + -8) = 0x1803372a1;
  return param_1;
}


```

## FUN_180338fb0 @ 180338fb0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180338fb0(longlong param_1,undefined8 *param_2,undefined8 param_3)

{
  code *pcVar1;
  NTSTATUS NVar2;
  longlong lVar3;
  PUCHAR pUVar4;
  void *pvVar5;
  void *_Memory;
  undefined1 *puVar6;
  undefined1 *puVar7;
  ulonglong uVar8;
  undefined8 uStackY_f0;
  undefined1 auStackY_e8 [8];
  undefined1 auStackY_e0 [24];
  PUCHAR local_80;
  PUCHAR pUStack_78;
  longlong local_70;
  ULONG local_68 [2];
  BCRYPT_KEY_HANDLE local_60;
  BCRYPT_ALG_HANDLE local_58;
  ULONG local_50 [2];
  PUCHAR local_48;
  PUCHAR pUStack_40;
  PUCHAR local_38;
  ulonglong local_30;

  local_30 = DAT_1806efbc0 ^ (ulonglong)auStackY_e8;
  if (*(longlong *)(param_1 + 0x40) == *(longlong *)(param_1 + 0x48)) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
    FUN_180201958(param_3);
    puVar7 = auStackY_e8;
    goto LAB_18033965b;
  }
  local_80 = (PUCHAR)0x0;
  pUStack_78 = (PUCHAR)0x0;
  local_70 = 0;
  FUN_180336770(&local_80,param_3);
  if (local_80 == pUStack_78) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
    puVar7 = auStackY_e8;
    if (local_80 != (PUCHAR)0x0) {
      if ((ulonglong)(local_70 - (longlong)local_80) < 0x1000) {
        pUVar4 = local_80;
      }
      else {
        pUVar4 = *(PUCHAR *)(local_80 + -8);
        if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)pUVar4)) {
LAB_180339622:
          pcVar1 = (code *)swi(0x29);
          pvVar5 = (void *)(*pcVar1)(5);
          puVar7 = puVar7 + 8;
          goto LAB_180339629;
        }
      }
      free(pUVar4);
      local_80 = (PUCHAR)0x0;
      pUStack_78 = (PUCHAR)0x0;
      local_70 = 0;
    }
    FUN_180201958(param_3);
    puVar7 = auStackY_e8;
  }
  else {
    local_58 = (BCRYPT_ALG_HANDLE)0x0;
    NVar2 = BCryptOpenAlgorithmProvider(&local_58,L"RSA",(LPCWSTR)0x0,0);
    if (NVar2 < 0) {
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0;
      FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
      if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
        BCryptCloseAlgorithmProvider(local_58,0);
      }
      puVar7 = auStackY_e8;
      if (local_80 != (PUCHAR)0x0) {
        if ((ulonglong)(local_70 - (longlong)local_80) < 0x1000) {
          pUVar4 = local_80;
        }
        else {
          pUVar4 = *(PUCHAR *)(local_80 + -8);
          if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)pUVar4)) goto LAB_180339622;
        }
        free(pUVar4);
        local_80 = (PUCHAR)0x0;
        pUStack_78 = (PUCHAR)0x0;
        local_70 = 0;
      }
      FUN_180201958(param_3);
      puVar7 = auStackY_e8;
      goto LAB_18033965b;
    }
    local_60 = (BCRYPT_KEY_HANDLE)0x0;
    NVar2 = BCryptImportKeyPair(local_58,(BCRYPT_KEY_HANDLE)0x0,L"RSAFULLPRIVATEBLOB",&local_60,
                                *(PUCHAR *)(param_1 + 0x40),
                                *(int *)(param_1 + 0x48) - *(int *)(param_1 + 0x40),0);
    if (NVar2 < 0) {
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0;
      FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
      if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
        BCryptDestroyKey(local_60);
      }
      if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
        BCryptCloseAlgorithmProvider(local_58,0);
      }
      puVar7 = auStackY_e8;
      if (local_80 != (PUCHAR)0x0) {
        if ((ulonglong)(local_70 - (longlong)local_80) < 0x1000) {
          pUVar4 = local_80;
        }
        else {
          pUVar4 = *(PUCHAR *)(local_80 + -8);
          if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)pUVar4)) goto LAB_180339622;
        }
        free(pUVar4);
        local_80 = (PUCHAR)0x0;
        pUStack_78 = (PUCHAR)0x0;
        local_70 = 0;
      }
      FUN_180201958(param_3);
      puVar7 = auStackY_e8;
      goto LAB_18033965b;
    }
    local_68[0] = 0;
    NVar2 = BCryptDecrypt(local_60,local_80,(int)pUStack_78 - (int)local_80,(void *)0x0,(PUCHAR)0x0,
                          0,(PUCHAR)0x0,0,local_68,2);
    if (NVar2 < 0) {
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0;
      FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
      if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
        BCryptDestroyKey(local_60);
      }
      if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
        BCryptCloseAlgorithmProvider(local_58,0);
      }
      puVar7 = auStackY_e8;
      if (local_80 != (PUCHAR)0x0) {
        if ((ulonglong)(local_70 - (longlong)local_80) < 0x1000) {
          pUVar4 = local_80;
        }
        else {
          pUVar4 = *(PUCHAR *)(local_80 + -8);
          if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)pUVar4)) goto LAB_180339622;
        }
        free(pUVar4);
        local_80 = (PUCHAR)0x0;
        pUStack_78 = (PUCHAR)0x0;
        local_70 = 0;
      }
      FUN_180201958(param_3);
      puVar7 = auStackY_e8;
      goto LAB_18033965b;
    }
    uVar8 = (ulonglong)local_68[0];
    local_48 = (PUCHAR)0x0;
    pUStack_40 = (PUCHAR)0x0;
    local_38 = (PUCHAR)0x0;
    if (local_68[0] == 0) {
LAB_1803393f8:
      local_50[0] = 0;
      NVar2 = BCryptDecrypt(local_60,local_80,(int)pUStack_78 - (int)local_80,(void *)0x0,
                            (PUCHAR)0x0,0,local_48,local_68[0],local_50,2);
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0;
      if (NVar2 < 0) {
        FUN_1801a9a24(param_2,&DAT_1805c0ae9,0);
        if (local_48 != (PUCHAR)0x0) {
          if ((ulonglong)((longlong)local_38 - (longlong)local_48) < 0x1000) {
            pUVar4 = local_48;
          }
          else {
            pUVar4 = *(PUCHAR *)(local_48 + -8);
            if ((PUCHAR)0x1f < local_48 + (-8 - (longlong)pUVar4)) goto LAB_1803395a3;
          }
          free(pUVar4);
          local_48 = (PUCHAR)0x0;
          pUStack_40 = (PUCHAR)0x0;
          local_38 = (PUCHAR)0x0;
        }
        if (local_60 != (BCRYPT_KEY_HANDLE)0x0) {
          BCryptDestroyKey(local_60);
        }
        if (local_58 != (BCRYPT_ALG_HANDLE)0x0) {
          BCryptCloseAlgorithmProvider(local_58,0);
        }
        puVar7 = auStackY_e8;
        if (local_80 != (PUCHAR)0x0) {
          if ((ulonglong)(local_70 - (longlong)local_80) < 0x1000) {
            pUVar4 = local_80;
          }
          else {
            pUVar4 = *(PUCHAR *)(local_80 + -8);
            if ((PUCHAR)0x1f < local_80 + (-8 - (longlong)pUVar4)) goto LAB_180339622;
          }
          free(pUVar4);
          local_80 = (PUCHAR)0x0;
          pUStack_78 = (PUCHAR)0x0;
          local_70 = 0;
        }
        FUN_180201958(param_3);
        puVar7 = auStackY_e8;
        goto LAB_18033965b;
      }
      FUN_1801a9a24(param_2,local_48,local_50[0]);
      puVar7 = auStackY_e8;
      puVar6 = auStackY_e8;
      if (local_48 != (PUCHAR)0x0) {
        pUVar4 = local_48;
        if ((ulonglong)((longlong)local_38 - (longlong)local_48) < 0x1000) goto LAB_1803395aa;
        pUVar4 = *(PUCHAR *)(local_48 + -8);
        puVar7 = auStackY_e8;
        if ((PUCHAR)0x1f < local_48 + (-8 - (longlong)pUVar4)) goto LAB_1803395a3;
        goto LAB_1803395ad;
      }
    }
    else {
      if ((ulonglong)local_68[0] < 0x1000) {
        local_48 = (PUCHAR)FUN_1803cb150();
LAB_1803393c8:
        pUVar4 = local_48 + uVar8;
        local_38 = pUVar4;
        FUN_180455320(local_48,0,uVar8);
        pUStack_40 = pUVar4;
        goto LAB_1803393f8;
      }
      if ((ulonglong)local_68[0] + 0x27 <= uVar8) {
                    /* WARNING: Subroutine does not return */
        FUN_180006de0();
      }
      lVar3 = FUN_1803cb150();
      if (lVar3 != 0) {
        local_48 = (PUCHAR)(lVar3 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)(local_48 + -8) = lVar3;
        goto LAB_1803393c8;
      }
LAB_1803395a3:
      pcVar1 = (code *)swi(0x29);
      pUVar4 = (PUCHAR)(*pcVar1)(5);
      puVar6 = auStackY_e0;
LAB_1803395aa:
      puVar7 = puVar6;
LAB_1803395ad:
      *(undefined8 *)(puVar7 + -8) = 0x1803395b2;
      free(pUVar4);
      *(undefined8 *)(puVar7 + 0xa0) = 0;
      *(undefined8 *)(puVar7 + 0xa8) = 0;
      *(undefined8 *)(puVar7 + 0xb0) = 0;
    }
    if (*(BCRYPT_KEY_HANDLE *)(puVar7 + 0x88) != (BCRYPT_KEY_HANDLE)0x0) {
      *(undefined8 *)(puVar7 + -8) = 0x1803395d9;
      BCryptDestroyKey(*(BCRYPT_KEY_HANDLE *)(puVar7 + 0x88));
    }
    if (*(BCRYPT_ALG_HANDLE *)(puVar7 + 0x90) != (BCRYPT_ALG_HANDLE)0x0) {
      *(undefined8 *)(puVar7 + -8) = 0x1803395ef;
      BCryptCloseAlgorithmProvider(*(BCRYPT_ALG_HANDLE *)(puVar7 + 0x90),0);
    }
    pvVar5 = *(void **)(puVar7 + 0x68);
    if (pvVar5 != (void *)0x0) {
      if ((ulonglong)(*(longlong *)(puVar7 + 0x78) - (longlong)pvVar5) < 0x1000) {
LAB_180339629:
        _Memory = pvVar5;
      }
      else {
        _Memory = *(void **)((longlong)pvVar5 + -8);
        if (0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)_Memory))) goto LAB_180339622;
      }
      *(undefined8 *)(puVar7 + -8) = 0x180339631;
      free(_Memory);
      *(undefined8 *)(puVar7 + 0x68) = 0;
      *(undefined8 *)(puVar7 + 0x70) = 0;
      *(undefined8 *)(puVar7 + 0x78) = 0;
    }
    *(undefined8 *)(puVar7 + -8) = 0x180339647;
    FUN_180201958(param_3);
  }
LAB_18033965b:
  *(undefined8 *)(puVar7 + -8) = 0x18033966b;
  return param_2;
}


```

## FUN_180391bb0 @ 180391bb0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4
FUN_180391bb0(longlong *param_1,longlong param_2,char *param_3,undefined8 param_4,undefined8 param_5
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

  local_58 = DAT_1806efbc0 ^ (ulonglong)auStackY_1b8;
  lVar1 = param_1[2];
  *param_6 = 0;
  uVar2 = *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8);
  *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8) = *(undefined8 *)(lVar1 + 0x98);
  iVar7 = send(*(SOCKET *)(lVar1 + 0x98),param_3,(int)param_4,0);
  cVar6 = FUN_1803707c0((longlong)iVar7,param_6);
  if (cVar6 == '\0') {
    iVar7 = WSAGetLastError();
    if (iVar7 == 0x2733) {
      uVar11 = 0x51;
    }
    else {
      uVar8 = FUN_1803b9c10(iVar7,local_158,0x100);
      FUN_18038cfd0(param_2,"Send failure: %s",uVar8);
      *(int *)(param_2 + 0xa50) = iVar7;
      uVar11 = 0x37;
    }
  }
  else {
    uVar11 = 0;
    uVar8 = FUN_180394840(param_2);
    lVar9 = FUN_180398900(uVar8,lVar1 + 0x138);
    if (1000 < lVar9) {
      iVar7 = WSAIoctl(*(undefined8 *)(lVar1 + 0x98),0x4004747b,0,0);
      if (((iVar7 == 0) && (local_168[0] != *(int *)(lVar1 + 0x148))) &&
         (iVar7 = setsockopt(*(SOCKET *)(lVar1 + 0x98),0xffff,0x1001,(char *)local_168,4),
         iVar7 == 0)) {
        *(int *)(lVar1 + 0x148) = local_168[0];
      }
      puVar10 = (undefined4 *)FUN_180394840(param_2);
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
    FUN_18038d140(param_2,param_1,"send(len=%zu) -> %d, %zu",param_4);
  }
  *(undefined8 *)(param_1[3] + 400 + (longlong)(int)param_1[4] * 8) = uVar2;
  return uVar11;
}


```

## FUN_180374cc0 @ 180374cc0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
FUN_180374cc0(longlong param_1,longlong *param_2,uint param_3,longlong param_4,uint param_5,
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

  local_40 = DAT_1806efbc0 ^ (ulonglong)auStackY_c8;
  iVar7 = 0;
  uVar8 = 0;
  local_78 = param_8;
  local_80 = param_4;
  if ((int)param_2[1] == 0) {
LAB_180374e08:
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
        goto LAB_180374ffe;
      }
      piVar2 = local_78;
      lVar13 = local_80;
      uVar14 = *(uint *)(param_2 + 1);
      uVar8 = uVar8 + 1;
    } while (uVar8 < uVar14);
    if (uVar14 == 0) goto LAB_180374e08;
    iVar3 = FUN_18039d0b0(*param_2,(ulonglong)uVar14,0);
    if (iVar3 < 0) {
      *piVar2 = 0;
      return 0xc;
    }
    if (iVar3 != 0) goto LAB_180374e69;
  }
  WSAWaitForMultipleEvents(1,param_1 + 0x2b0,0,param_6);
LAB_180374e69:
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
          goto LAB_180374f2e;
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
LAB_180374f2e:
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
LAB_180374ffe:
  *local_78 = iVar7;
  return uVar5;
}


```

## FUN_180393b20 @ 180393b20

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180393b20(longlong param_1,int *param_2,SOCKET *param_3)

{
  int iVar1;
  SOCKET SVar2;
  undefined8 uVar3;
  undefined1 auStack_148 [32];
  undefined1 local_128 [256];
  ulonglong local_28;

  local_28 = DAT_1806efbc0 ^ (ulonglong)auStack_148;
  if (*(longlong *)(param_1 + 0x240) == 0) {
    SVar2 = socket(*param_2,param_2[1],param_2[2]);
    *param_3 = SVar2;
    if ((SVar2 == 0xffffffffffffffff) && (iVar1 = WSAGetLastError(), iVar1 == 8)) {
      return 0x1b;
    }
  }
  else {
    FUN_180371b60(param_1,1);
    SVar2 = (**(code **)(param_1 + 0x240))(*(undefined8 *)(param_1 + 0x248),0,param_2);
    *param_3 = SVar2;
    FUN_180371b60(param_1,0);
  }
  if (*param_3 == 0xffffffffffffffff) {
    iVar1 = WSAGetLastError();
    uVar3 = FUN_1803b9c10(iVar1,local_128,0x100);
    FUN_18038cfd0(param_1,"failed to open socket: %s",uVar3);
    uVar3 = 7;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


```

## FUN_180391de0 @ 180391de0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_180391de0(longlong *param_1,longlong param_2,char *param_3,undefined8 param_4,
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

  local_48 = DAT_1806efbc0 ^ (ulonglong)auStack_178;
  lVar1 = param_1[2];
  iVar7 = 0;
  *param_5 = 0;
  iVar4 = recv(*(SOCKET *)(lVar1 + 0x98),param_3,(int)param_4,0);
  cVar3 = FUN_1803707c0((longlong)iVar4,param_5);
  if (cVar3 == '\0') {
    iVar4 = WSAGetLastError();
    if (iVar4 == 0x2733) {
      iVar7 = 0x51;
    }
    else {
      uVar5 = FUN_1803b9c10(iVar4,local_148,0x100);
      FUN_18038cfd0(param_2,"Recv failure: %s",uVar5);
      *(int *)(param_2 + 0xa50) = iVar4;
      iVar7 = 0x38;
    }
  }
  if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
      ((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8)))
      )) && (0 < *(int *)(*param_1 + 0xc))) {
    local_150 = *param_5;
    local_158 = iVar7;
    FUN_18038d140(param_2,param_1,"recv(len=%zu) -> %d, %zu",param_4);
  }
  if ((iVar7 == 0) && ((*(byte *)(lVar1 + 0x150) & 1) == 0)) {
    puVar6 = (undefined8 *)FUN_180394840(param_2);
    uVar5 = *puVar6;
    uVar2 = puVar6[1];
    *(uint *)(lVar1 + 0x150) = *(uint *)(lVar1 + 0x150) | 1;
    *(undefined8 *)(lVar1 + 0x128) = uVar5;
    *(undefined8 *)(lVar1 + 0x130) = uVar2;
  }
  return iVar7;
}


```

## FUN_180391400 @ 180391400

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180391400(longlong *param_1,longlong param_2,undefined1 *param_3)

{
  char *pcVar1;
  int iVar2;
  undefined1 auStack_438 [32];
  char local_418 [1024];
  ulonglong local_18;

  local_18 = DAT_1806efbc0 ^ (ulonglong)auStack_438;
  if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) {
    pcVar1 = (char *)param_1[2];
    if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
        ((*(longlong *)(param_2 + 0x1030) == 0 ||
         (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc))) {
      FUN_18038d140(param_2,param_1,"cf_socket_shutdown, fd=%zu",*(undefined8 *)(pcVar1 + 0x98));
    }
    if (((*(longlong *)(pcVar1 + 0x98) != -1) && (*pcVar1 == '\x03')) &&
       (iVar2 = FUN_1803b9be0(*(longlong *)(pcVar1 + 0x98),1), -1 < iVar2)) {
      recv(*(SOCKET *)(pcVar1 + 0x98),local_418,0x400,0);
    }
  }
  *param_3 = 1;
  return 0;
}


```

## FUN_180392320 @ 180392320

```c

int FUN_180392320(longlong *param_1,longlong param_2,undefined1 *param_3)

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
    iVar3 = FUN_1803933e0();
    if (iVar3 == 0) {
      if (*pcVar1 == '\x05') {
        pcVar2 = (char *)param_1[2];
        iVar3 = connect(*(SOCKET *)(pcVar2 + 0x98),(sockaddr *)(pcVar2 + 0x18),
                        *(int *)(pcVar2 + 0x14));
        if (iVar3 == -1) {
          iVar3 = WSAGetLastError();
          iVar3 = FUN_180393a70(param_2,pcVar2 + 0xa0,iVar3);
          if (iVar3 != 0) {
            return iVar3;
          }
        }
        else {
          *(uint *)(pcVar2 + 0x150) = *(uint *)(pcVar2 + 0x150) | 8;
          FUN_180393840(param_1,param_2);
          if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
              ((*(longlong *)(param_2 + 0x1030) == 0 ||
               (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
             (0 < *(int *)(*param_1 + 0xc))) {
            pcVar5 = pcVar2 + 0xce;
            puVar4 = &DAT_180571ba0;
            if (*pcVar2 == '\x05') {
              puVar4 = &DAT_180570b60;
            }
            FUN_18038d140(param_2,param_1,"%s socket %zu connected: [%s:%d] -> [%s:%d]",puVar4,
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
          FUN_18038d140(param_2,param_1,"cf_udp_connect(), opened socket=%zu (%s:%d)",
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
      FUN_18038d140(param_2,param_1,"cf_udp_connect(), open failed -> %d",iVar3);
    }
  }
  return iVar3;
}


```

## FUN_180391630 @ 180391630

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_180391630(longlong *param_1,longlong param_2,undefined1 *param_3)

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

  local_48 = DAT_1806efbc0 ^ (ulonglong)auStack_188;
  if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) {
LAB_180391a19:
    *param_3 = 1;
    return 0;
  }
  lVar3 = param_1[2];
  iVar9 = 7;
  *param_3 = 0;
  if (*(longlong *)(lVar3 + 0x98) == -1) {
    iVar9 = FUN_1803933e0();
    if (iVar9 == 0) {
      if ((*(byte *)((longlong)param_1 + 0x24) & 1) != 0) goto LAB_180391a19;
      iVar10 = -1;
      if ((*(uint *)(param_1[3] + 0x2f0) >> 0x13 & 1) == 0) {
        lVar4 = param_1[2];
        iVar10 = connect(*(SOCKET *)(lVar4 + 0x98),(sockaddr *)(lVar4 + 0x18),*(int *)(lVar4 + 0x14)
                        );
      }
      iVar11 = WSAGetLastError();
      FUN_180393840(param_1,param_2);
      if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
          ((*(longlong *)(param_2 + 0x1030) == 0 ||
           (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc)))
      {
        local_168 = CONCAT44(local_168._4_4_,(uint)*(ushort *)(lVar3 + 0xfe));
        FUN_18038d140(param_2,param_1,"local address %s port %d...",lVar3 + 0xce);
      }
      if (iVar10 != -1) goto LAB_18039179c;
      iVar9 = FUN_180393a70(param_2,lVar3 + 0xa0,iVar11);
      goto LAB_18039174d;
    }
  }
  else {
LAB_18039179c:
    uVar12 = FUN_18039db30(0xffffffffffffffff,0xffffffffffffffff,*(undefined8 *)(lVar3 + 0x98),0);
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
LAB_180391907:
      FUN_18038d140(param_2,param_1,pcVar14,*(undefined8 *)(lVar3 + 0x98));
      return 0;
    }
    if ((uVar12 == 2) || ((*(uint *)(param_1[3] + 0x2f0) & 0x80000) != 0)) {
      cVar8 = FUN_180393f70(*(undefined8 *)(lVar3 + 0x98),lVar3 + 0x14c);
      if (cVar8 != '\0') {
        puVar13 = (undefined4 *)FUN_180394840(param_2);
        uVar5 = puVar13[1];
        uVar6 = puVar13[2];
        uVar7 = puVar13[3];
        *(undefined4 *)(lVar3 + 0x118) = *puVar13;
        *(undefined4 *)(lVar3 + 0x11c) = uVar5;
        *(undefined4 *)(lVar3 + 0x120) = uVar6;
        *(undefined4 *)(lVar3 + 0x124) = uVar7;
        FUN_180393840(param_1,param_2);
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
        goto LAB_180391907;
      }
    }
    else if ((uVar12 & 4) != 0) {
      if ((((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
          ((*(longlong *)(param_2 + 0x1030) == 0 ||
           (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) && (0 < *(int *)(*param_1 + 0xc)))
      {
        FUN_18038d140(param_2,param_1,"poll/select error on fd=%zu",*(undefined8 *)(lVar3 + 0x98));
      }
      FUN_180393f70(*(undefined8 *)(lVar3 + 0x98),lVar3 + 0x14c);
      iVar9 = 7;
      goto LAB_180391756;
    }
LAB_18039174d:
    if (iVar9 == 0) {
      return 0;
    }
  }
LAB_180391756:
  FUN_180393840(param_1,param_2);
  if (*(int *)(lVar3 + 0x14c) == 0) {
    FUN_1803a28b0(local_148,0x100,"peer closed",0xb);
  }
  else {
    *(int *)(param_2 + 0xa50) = *(int *)(lVar3 + 0x14c);
    WSASetLastError(*(int *)(lVar3 + 0x14c));
    FUN_1803b9c10(*(undefined4 *)(lVar3 + 0x14c),local_148,0x100);
  }
  s = *(SOCKET *)(lVar3 + 0x98);
  if (s == 0xffffffffffffffff) goto LAB_18039199b;
  lVar4 = param_1[3];
  if (lVar4 == 0) {
LAB_180391987:
    closesocket(s);
  }
  else {
    if (*(longlong *)(lVar4 + 0x40) == 0) {
      FUN_180371950(param_2,s);
      goto LAB_180391987;
    }
    FUN_180371950(param_2,s);
    FUN_180371b60(param_2,1);
    (**(code **)(lVar4 + 0x40))(*(undefined8 *)(lVar4 + 0x48),s);
    FUN_180371b60(param_2,0);
  }
  *(undefined8 *)(lVar3 + 0x98) = 0xffffffffffffffff;
LAB_18039199b:
  if (((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
     ((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))
     ) {
    uVar1 = *(ushort *)(lVar3 + 0xfe);
    uVar2 = *(undefined2 *)(lVar3 + 0xfc);
    local_158 = FUN_1803b9c10(*(undefined4 *)(lVar3 + 0x14c),local_148,0x100);
    local_168 = lVar3 + 0xce;
    local_160 = (uint)uVar1;
    FUN_18038d0c0(param_2,"connect to %s port %u from %s port %d failed: %s",lVar3 + 0xa0,uVar2);
  }
  *param_3 = 0;
  return iVar9;
}


```
