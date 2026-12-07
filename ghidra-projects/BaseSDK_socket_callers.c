# Ghidra address decompilations

Generated for local callgraph reconnaissance.

## 0x1803933e0 - FUN_1803933e0

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int FUN_1803933e0(longlong *param_1,longlong param_2)

{
  SOCKET *pSVar1;
  longlong lVar2;
  undefined1 *puVar3;
  SOCKET s;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  undefined4 *puVar12;
  int *piVar13;
  undefined8 uVar14;
  undefined1 auStackY_178 [32];
  char local_148 [16];
  undefined1 local_138 [256];
  ulonglong local_38;

  local_38 = DAT_1806efbc0 ^ (ulonglong)auStackY_178;
  lVar2 = param_1[2];
  puVar12 = (undefined4 *)FUN_180394840(param_2);
  pSVar1 = (SOCKET *)(lVar2 + 0x98);
  uVar4 = puVar12[1];
  uVar5 = puVar12[2];
  uVar6 = puVar12[3];
  *(undefined4 *)(lVar2 + 0x108) = *puVar12;
  *(undefined4 *)(lVar2 + 0x10c) = uVar4;
  *(undefined4 *)(lVar2 + 0x110) = uVar5;
  *(undefined4 *)(lVar2 + 0x114) = uVar6;
  iVar9 = FUN_180393b20(param_2,lVar2 + 8,pSVar1);
  if (iVar9 == 0) {
    puVar3 = (undefined1 *)param_1[2];
    puVar3[0x100] = *puVar3;
    cVar8 = FUN_18038ddd0(puVar3 + 0x18,*(undefined4 *)(puVar3 + 0x14),puVar3 + 0xa0,puVar3 + 0xfc);
    if (cVar8 == '\0') {
      piVar13 = _errno();
      *(int *)(puVar3 + 0x14c) = *piVar13;
      piVar13 = _errno();
      iVar9 = *piVar13;
      piVar13 = _errno();
      iVar10 = *piVar13;
      uVar14 = FUN_1803b9c10(iVar9,local_138,0x100);
      FUN_18038cfd0(param_2,"curl_sa_addr inet_ntop() failed with errno %d: %s",iVar10,uVar14);
      iVar9 = 2;
    }
    else {
      bVar7 = false;
      if (((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
         ((*(longlong *)(param_2 + 0x1030) == 0 ||
          (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) {
        FUN_18038d0c0(param_2,"  Trying %s:%d...",lVar2 + 0xa0,*(undefined2 *)(lVar2 + 0xfc));
      }
      if ((*(int *)(lVar2 + 8) == 2) && (*(int *)(lVar2 + 0xc) == 1)) {
        if ((*(uint *)(param_2 + 0x798) & 0x1000000) != 0) {
          local_148[0] = '\x01';
          local_148[1] = '\0';
          local_148[2] = '\0';
          local_148[3] = '\0';
          iVar9 = setsockopt(*pSVar1,6,1,local_148,4);
          if ((((iVar9 < 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
              ((*(longlong *)(param_2 + 0x1030) == 0 ||
               (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8))))) &&
             (0 < *(int *)(*param_1 + 0xc))) {
            iVar9 = WSAGetLastError();
            uVar14 = FUN_1803b9c10(iVar9,local_138,0x100);
            FUN_18038d140(param_2,param_1,"Could not set TCP_NODELAY: %s",uVar14);
          }
        }
        if ((*(uint *)(param_2 + 0x798) & 0x40000000) != 0) {
          FUN_180393c00(param_1,param_2,*pSVar1);
        }
      }
      if (*(longlong *)(param_2 + 0x230) != 0) {
        FUN_180371b60(param_2,1);
        iVar9 = (**(code **)(param_2 + 0x230))(*(undefined8 *)(param_2 + 0x238),*pSVar1,0);
        FUN_180371b60(param_2,0);
        if (iVar9 == 2) {
          bVar7 = true;
        }
        else if (iVar9 != 0) {
          iVar9 = 0x2a;
          goto LAB_1803934bc;
        }
      }
      iVar9 = 0;
      if (*(int *)(lVar2 + 8) == 2) {
        iVar9 = FUN_180392e70(param_2,param_1[3],*pSVar1,2);
        if (iVar9 != 0) {
          if (iVar9 == 1) {
            iVar9 = 7;
          }
          goto LAB_1803934bc;
        }
      }
      iVar10 = FUN_1803b9be0(*pSVar1,1);
      if (iVar10 < 0) {
        iVar9 = 1;
        iVar10 = WSAGetLastError();
        *(int *)(lVar2 + 0x14c) = iVar10;
      }
      else {
        *(uint *)(lVar2 + 0x150) = *(uint *)(lVar2 + 0x150) & 0xfffffff7;
        uVar11 = 0;
        if (*(int *)(lVar2 + 0xc) != 2) {
          uVar11 = 8;
        }
        *(uint *)(lVar2 + 0x150) = *(uint *)(lVar2 + 0x150) | uVar11;
        if (iVar9 == 0) {
          if (bVar7) {
            FUN_180393840(param_1,param_2);
            puVar12 = (undefined4 *)FUN_180394840(param_2);
            uVar4 = puVar12[1];
            uVar5 = puVar12[2];
            uVar6 = puVar12[3];
            *(undefined4 *)(lVar2 + 0x118) = *puVar12;
            *(undefined4 *)(lVar2 + 0x11c) = uVar4;
            *(undefined4 *)(lVar2 + 0x120) = uVar5;
            *(undefined4 *)(lVar2 + 0x124) = uVar6;
            *(uint *)((longlong)param_1 + 0x24) = *(uint *)((longlong)param_1 + 0x24) | 1;
          }
          goto LAB_180393724;
        }
      }
    }
  }
LAB_1803934bc:
  s = *pSVar1;
  if (s == 0xffffffffffffffff) goto LAB_180393724;
  lVar2 = param_1[3];
  if (lVar2 == 0) {
LAB_180393714:
    closesocket(s);
  }
  else {
    if (*(longlong *)(lVar2 + 0x40) == 0) {
      FUN_180371950(param_2,s);
      goto LAB_180393714;
    }
    FUN_180371950(param_2,s);
    FUN_180371b60(param_2,1);
    (**(code **)(lVar2 + 0x40))(*(undefined8 *)(lVar2 + 0x48),s);
    FUN_180371b60(param_2,0);
  }
  *pSVar1 = 0xffffffffffffffff;
LAB_180393724:
  if (((param_2 != 0) && ((*(uint *)(param_2 + 0x798) & 0x100000) != 0)) &&
     (((*(longlong *)(param_2 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_2 + 0x1030) + 8)))
      && (0 < *(int *)(*param_1 + 0xc))))) {
    FUN_18038d140(param_2,param_1,"cf_socket_open() -> %d, fd=%zu",iVar9);
  }
  return iVar9;
}


```

## 0x180393a70 - FUN_180393a70

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180393a70(longlong param_1,undefined8 param_2,int param_3)

{
  undefined8 uVar1;
  undefined1 auStack_148 [32];
  undefined1 local_128 [256];
  ulonglong local_28;

  local_28 = DAT_1806efbc0 ^ (ulonglong)auStack_148;
  if (((param_3 == 0xb) || (param_3 == 0x2733)) || (param_3 == 0x2734)) {
    uVar1 = 0;
  }
  else {
    if (((param_1 != 0) && ((*(uint *)(param_1 + 0x798) & 0x100000) != 0)) &&
       ((*(longlong *)(param_1 + 0x1030) == 0 || (0 < *(int *)(*(longlong *)(param_1 + 0x1030) + 8))
        ))) {
      uVar1 = FUN_1803b9c10(param_3,local_128,0x100);
      FUN_18038d0c0(param_1,"Immediate connect fail for %s: %s",param_2,uVar1);
    }
    *(int *)(param_1 + 0xa50) = param_3;
    uVar1 = 7;
  }
  return uVar1;
}


```

## 0x180393b20 - FUN_180393b20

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

## 0x180392320 - FUN_180392320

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

## 0x180391630 - FUN_180391630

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
