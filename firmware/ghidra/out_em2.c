// ===== FUN_0c021f2a @ 0c021f2a (query 0x0C021F2A)

int FUN_0c021f2a(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  short *psVar4;
  int iStack_1c;
  int iStack_18;
  
  iStack_1c = 0;
  FUN_0c021f1c(1);
  iVar1 = FUN_0c0223a6(4,0x10);
  if (iVar1 == -1) {
    iStack_1c = -3;
  }
  else {
    FUN_0c021f1c(2);
    if (*PTR_DAT_0c0221d4 == '\r') {
      *PTR_DAT_0c0221d8 = 0x5c;
      *(undefined4 *)PTR_DAT_0c0221dc = 1;
      *PTR_DAT_0c0221e0 = 1;
    }
    iVar1 = DAT_0c0221e4 + (*(uint *)(PTR_DAT_0c0221e8 + 0x10) & 0xfffffffc);
    iStack_18 = 0;
    uVar3 = *(uint *)(PTR_DAT_0c0221e8 + 0x10);
    if (uVar3 < *(uint *)(PTR_DAT_0c0221e8 + 0x3c)) {
      do {
        FUN_0c022426(uVar3,(int)*(short *)(iVar1 + iStack_18 * 2));
        iVar2 = FUN_0c0222d0(uVar3,*(undefined2 *)(iVar1 + iStack_18 * 2),PTR_PTR_0c0221ec);
        if (iVar2 != 0) {
          iStack_1c = -2;
          break;
        }
        iStack_18 = iStack_18 + 1;
        uVar3 = uVar3 + 2;
      } while (uVar3 < *(uint *)(PTR_DAT_0c0221e8 + 0x3c));
    }
    if ((*PTR_DAT_0c0221d4 == '\r') && (iStack_1c == 0)) {
      *PTR_DAT_0c0221d8 = 0x5d;
      *(undefined4 *)PTR_DAT_0c0221dc = 1;
      *PTR_DAT_0c0221e0 = 1;
    }
    if (iStack_1c == 0) {
      FUN_0c021f1c(3);
      iVar1 = 0;
      psVar4 = *(short **)(PTR_DAT_0c0221e8 + 0x10);
      if (psVar4 < *(short **)(PTR_DAT_0c0221e8 + 0x3c)) {
        do {
          if (*psVar4 !=
              *(short *)(DAT_0c0221e4 + (*(uint *)(PTR_DAT_0c0221e8 + 0x10) & 0xfffffffc) +
                        iVar1 * 2)) {
            iStack_1c = -4;
            break;
          }
          iVar1 = iVar1 + 1;
          psVar4 = psVar4 + 1;
        } while (psVar4 < *(short **)(PTR_DAT_0c0221e8 + 0x3c));
      }
      if ((*PTR_DAT_0c0221d4 == '\r') && (iStack_1c == 0)) {
        *PTR_DAT_0c0221d8 = 0x5e;
        *(undefined4 *)PTR_DAT_0c0221dc = 1;
        *PTR_DAT_0c0221e0 = 1;
      }
    }
  }
  return iStack_1c;
}


// ===== FUN_0c022088 @ 0c022088 (query 0x0C022088)

int FUN_0c022088(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  short *psVar5;
  int iStack_1c;
  
  FUN_0c021f1c(1);
  if (*PTR_DAT_0c0221d4 == '\r') {
    *PTR_DAT_0c0221d8 = 0x58;
    *(undefined4 *)PTR_DAT_0c0221dc = 1;
    *PTR_DAT_0c0221e0 = 1;
  }
  FUN_0c022364();
  if (*PTR_DAT_0c0221d4 == '\r') {
    *PTR_DAT_0c0221d8 = 0x59;
    *(undefined4 *)PTR_DAT_0c0221dc = 1;
    *PTR_DAT_0c0221e0 = 1;
  }
  iVar1 = FUN_0c0222d0(*(undefined4 *)PTR_DAT_0c0221e8,0xffff,40000000);
  if (*PTR_DAT_0c0221d4 == '\r') {
    *PTR_DAT_0c0221d8 = 0x5a;
    *(undefined4 *)PTR_DAT_0c0221dc = 1;
    *PTR_DAT_0c0221e0 = 1;
  }
  if ((iVar1 == 0) &&
     (iVar1 = FUN_0c0222d0(*(int *)(PTR_DAT_0c0221e8 + 0x4c) + -2,0xffff,40000000),
     *PTR_DAT_0c0221d4 == '\r')) {
    *PTR_DAT_0c0221d8 = 0x5b;
    *(undefined4 *)PTR_DAT_0c0221dc = 1;
    *PTR_DAT_0c0221e0 = 1;
  }
  if (iVar1 == 0) {
    FUN_0c021f1c(2);
    if (*PTR_DAT_0c0221d4 == '\r') {
      *PTR_DAT_0c0221d8 = 0x5c;
      *(undefined4 *)PTR_DAT_0c0221dc = 1;
      *PTR_DAT_0c0221e0 = 1;
    }
    iVar3 = DAT_0c0221e4;
    iStack_1c = 0;
    uVar4 = *(uint *)PTR_DAT_0c0221e8;
    if (uVar4 < *(uint *)(PTR_DAT_0c0221e8 + 0x4c)) {
      do {
        FUN_0c022426(uVar4,(int)*(short *)(iVar3 + iStack_1c * 2));
        iVar2 = FUN_0c0222d0(uVar4,*(undefined2 *)(iVar3 + iStack_1c * 2),PTR_PTR_0c0221ec);
        if (iVar2 != 0) {
          iVar1 = -2;
          break;
        }
        iStack_1c = iStack_1c + 1;
        uVar4 = uVar4 + 2;
      } while (uVar4 < *(uint *)(PTR_DAT_0c022444 + 0x4c));
    }
    if ((*PTR_DAT_0c022448 == '\r') && (iVar1 == 0)) {
      *PTR_DAT_0c02244c = 0x5d;
      *(undefined4 *)PTR_DAT_0c022450 = 1;
      *PTR_DAT_0c022454 = 1;
    }
  }
  if (iVar1 == 0) {
    FUN_0c021f1c(3);
    iVar3 = 0;
    psVar5 = *(short **)PTR_DAT_0c022444;
    if (psVar5 < *(short **)(PTR_DAT_0c022444 + 0x4c)) {
      do {
        if (*psVar5 != *(short *)(DAT_0c022458 + iVar3 * 2)) {
          iVar1 = -4;
          break;
        }
        iVar3 = iVar3 + 1;
        psVar5 = psVar5 + 1;
      } while (psVar5 < *(short **)(PTR_DAT_0c022444 + 0x4c));
    }
    if ((*PTR_DAT_0c022448 == '\r') && (iVar1 == 0)) {
      *PTR_DAT_0c02244c = 0x5e;
      *(undefined4 *)PTR_DAT_0c022450 = 1;
      *PTR_DAT_0c022454 = 1;
    }
  }
  return iVar1;
}


// ===== FUN_0c02229e @ 0c02229e (query 0x0C02229E)

void FUN_0c02229e(void)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)PTR_FUN_0c02245c)();
  *(undefined4 *)PTR_DAT_0c022460 = uVar1;
  return;
}


// ===== FUN_0c0222ae @ 0c0222ae (query 0x0C0222AE)

bool FUN_0c0222ae(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = (*(code *)PTR_FUN_0c02245c)();
  uVar2 = (*(code *)PTR_FUN_0c022464)(uVar1,*(undefined4 *)PTR_DAT_0c022460);
  return param_1 < uVar2;
}


// ===== FUN_0c0222d0 @ 0c0222d0 (query 0x0C0222D0)

undefined4 FUN_0c0222d0(ushort *param_1,ushort param_2,undefined4 param_3)

{
  int iVar1;
  
  FUN_0c02229e();
  do {
    if ((*param_1 & 0x80) == (param_2 & 0x80)) {
      if (param_2 == *param_1) {
        return 0;
      }
    }
    else if ((*param_1 & 0x20) != 0) {
      if ((*param_1 & 0x80) != (param_2 & 0x80)) {
        return 0xfffffffd;
      }
      if (param_2 == *param_1) {
        return 0;
      }
      return 0xfffffffd;
    }
    iVar1 = FUN_0c0222ae(param_3);
    if (iVar1 != 0) {
      return 0xfffffffd;
    }
  } while( true );
}


// ===== FUN_0c0223a6 @ 0c0223a6 (query 0x0C0223A6)

undefined4 FUN_0c0223a6(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  do {
    param_2 = param_2 + -1;
    if (param_2 < param_1) {
      return 0;
    }
    if ((param_2 < 0) || (0x12 < param_2)) {
      return 0xffffffff;
    }
    uVar2 = *(uint *)(PTR_DAT_0c022444 + param_2 * 4);
    if (0xfffff < uVar2) {
      return 0xffffffff;
    }
    FUN_0c022386();
    iVar1 = FUN_0c0222d0(uVar2,0xffff,40000000);
  } while (iVar1 == 0);
  return 0xffffffff;
}


