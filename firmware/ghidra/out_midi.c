// ===== FUN_0c06c1da @ 0c06c1da (query 0x0C06C1DA)

undefined4 FUN_0c06c1da(short param_1,short param_2,short param_3,short param_4,short param_5)

{
  short sVar2;
  undefined4 uVar1;
  undefined1 local_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  undefined1 uStack_10;
  undefined1 uStack_f;
  
  *PTR_DAT_0c06c35c = 1;
  local_14 = 0;
  uStack_13 = 0;
  uStack_12 = 0;
  uStack_10 = 0;
  uStack_f = 0;
  if (((param_1 == 0xc0) && (param_2 == 0)) && (param_4 == -0x7ffe)) {
    sVar2 = (*(code *)PTR_FUN_0c06c360)();
    if (sVar2 == 1) {
      *PTR_DAT_0c06c364 = 0;
    }
    else if (sVar2 == 0) {
      *PTR_DAT_0c06c364 = 1;
    }
    else if (sVar2 == 2) {
      *PTR_DAT_0c06c364 = 2;
    }
    else {
      (*(code *)PTR_FUN_0c06c34c)(0);
    }
    sVar2 = (*(code *)PTR_FUN_0c06c368)();
    if (sVar2 == 1) {
      *PTR_DAT_0c06c36c = 0;
    }
    else if (sVar2 == 0) {
      *PTR_DAT_0c06c36c = 1;
    }
    else if (sVar2 == 2) {
      *PTR_DAT_0c06c36c = 2;
    }
    else {
      (*(code *)PTR_FUN_0c06c34c)(0);
    }
    if ((param_3 == 1) && (param_5 == 2)) {
      uStack_10 = 1;
      uStack_f = *PTR_DAT_0c06c364;
    }
    else {
      if ((param_3 != 2) || (param_5 != 2)) {
        if ((param_3 == 0) && (param_5 == 3)) {
          uStack_13 = PTR_DAT_0c06c374[5];
          local_14 = 0;
          uStack_12 = PTR_DAT_0c06c374[6];
          uVar1 = (*(code *)PTR_FUN_0c06c370)(3,&local_14);
          return uVar1;
        }
        goto LAB_0c06c2d6;
      }
      uStack_10 = 2;
      uStack_f = *PTR_DAT_0c06c36c;
    }
    uVar1 = (*(code *)PTR_FUN_0c06c370)(2,&uStack_10);
  }
  else {
LAB_0c06c2d6:
    uVar1 = (*(code *)PTR_FUN_0c06c34c)(0);
  }
  return uVar1;
}


// ===== FUN_0c06c2e4 @ 0c06c2e4 (query 0x0C06C32C)

/* WARNING: Removing unreachable block (ram,0x0c06c2fa) */

void FUN_0c06c2e4(short param_1,short param_2,uint param_3,short param_4,short param_5)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (int)(param_3 & 0xff00) >> 8;
  uVar2 = param_3 & 0xff;
  *PTR_DAT_0c06c35c = 1;
  if (((param_1 != 0x40) || (param_2 != 3)) || (param_5 != 0)) goto LAB_0c06c47a;
  if (param_4 != -0x7ffe) {
    if (param_4 == -0x7ffd) {
      if (uVar2 == 0) {
        if (uVar1 == 0) {
          *PTR_DAT_0c06c498 = 0;
        }
        else if (uVar1 == 1) {
          *PTR_DAT_0c06c498 = 1;
        }
        else if (uVar1 == 2) {
          *PTR_DAT_0c06c498 = 2;
        }
        else {
          if (uVar1 != 3) goto LAB_0c06c47a;
          *PTR_DAT_0c06c498 = 3;
        }
        goto LAB_0c06c46e;
      }
    }
    else if (((param_4 == -0x7ffc) && (uVar2 == 0)) && (uVar1 < 0x10)) {
      *PTR_DAT_0c06c49c = (char)((param_3 & 0xff00) >> 8);
      goto LAB_0c06c46e;
    }
LAB_0c06c47a:
    (*(code *)PTR_FUN_0c06c4a4)(0);
    return;
  }
  if (uVar1 == 0x11) {
    if (uVar2 == 0) {
      *PTR_DAT_0c06c48c = 1;
    }
    else {
      if (uVar2 != 3) goto LAB_0c06c47a;
      *PTR_DAT_0c06c48c = 0;
    }
  }
  else if (uVar1 == 0x22) {
    if (uVar2 == 0) {
      *PTR_DAT_0c06c490 = 1;
    }
    else {
      if (uVar2 != 3) goto LAB_0c06c47a;
      *PTR_DAT_0c06c490 = 0;
    }
  }
  else {
    if (uVar1 != 0x13) {
      if (uVar1 == 0x23) {
        if (uVar2 == 6) {
          *PTR_DAT_0c06c494 = 3;
          goto LAB_0c06c46e;
        }
      }
      else if (uVar1 == 3) {
        if (uVar2 == 7) {
          *PTR_DAT_0c06c494 = 4;
        }
        else if (uVar2 == 8) {
          *PTR_DAT_0c06c494 = 5;
        }
        else if (uVar2 == 9) {
          *PTR_DAT_0c06c494 = 6;
        }
        else {
          if (uVar2 != 10) goto LAB_0c06c47a;
          *PTR_DAT_0c06c494 = 7;
        }
        goto LAB_0c06c46e;
      }
      goto LAB_0c06c47a;
    }
    if (uVar2 != 6) goto LAB_0c06c47a;
    *PTR_DAT_0c06c494 = 2;
  }
LAB_0c06c46e:
  (*(code *)PTR_FUN_0c06c4a0)(0);
  return;
}


// ===== FUN_0c06c2e4 @ 0c06c2e4 (query 0x0C06C3A2)

/* WARNING: Removing unreachable block (ram,0x0c06c2fa) */

void FUN_0c06c2e4(short param_1,short param_2,uint param_3,short param_4,short param_5)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (int)(param_3 & 0xff00) >> 8;
  uVar2 = param_3 & 0xff;
  *PTR_DAT_0c06c35c = 1;
  if (((param_1 != 0x40) || (param_2 != 3)) || (param_5 != 0)) goto LAB_0c06c47a;
  if (param_4 != -0x7ffe) {
    if (param_4 == -0x7ffd) {
      if (uVar2 == 0) {
        if (uVar1 == 0) {
          *PTR_DAT_0c06c498 = 0;
        }
        else if (uVar1 == 1) {
          *PTR_DAT_0c06c498 = 1;
        }
        else if (uVar1 == 2) {
          *PTR_DAT_0c06c498 = 2;
        }
        else {
          if (uVar1 != 3) goto LAB_0c06c47a;
          *PTR_DAT_0c06c498 = 3;
        }
        goto LAB_0c06c46e;
      }
    }
    else if (((param_4 == -0x7ffc) && (uVar2 == 0)) && (uVar1 < 0x10)) {
      *PTR_DAT_0c06c49c = (char)((param_3 & 0xff00) >> 8);
      goto LAB_0c06c46e;
    }
LAB_0c06c47a:
    (*(code *)PTR_FUN_0c06c4a4)(0);
    return;
  }
  if (uVar1 == 0x11) {
    if (uVar2 == 0) {
      *PTR_DAT_0c06c48c = 1;
    }
    else {
      if (uVar2 != 3) goto LAB_0c06c47a;
      *PTR_DAT_0c06c48c = 0;
    }
  }
  else if (uVar1 == 0x22) {
    if (uVar2 == 0) {
      *PTR_DAT_0c06c490 = 1;
    }
    else {
      if (uVar2 != 3) goto LAB_0c06c47a;
      *PTR_DAT_0c06c490 = 0;
    }
  }
  else {
    if (uVar1 != 0x13) {
      if (uVar1 == 0x23) {
        if (uVar2 == 6) {
          *PTR_DAT_0c06c494 = 3;
          goto LAB_0c06c46e;
        }
      }
      else if (uVar1 == 3) {
        if (uVar2 == 7) {
          *PTR_DAT_0c06c494 = 4;
        }
        else if (uVar2 == 8) {
          *PTR_DAT_0c06c494 = 5;
        }
        else if (uVar2 == 9) {
          *PTR_DAT_0c06c494 = 6;
        }
        else {
          if (uVar2 != 10) goto LAB_0c06c47a;
          *PTR_DAT_0c06c494 = 7;
        }
        goto LAB_0c06c46e;
      }
      goto LAB_0c06c47a;
    }
    if (uVar2 != 6) goto LAB_0c06c47a;
    *PTR_DAT_0c06c494 = 2;
  }
LAB_0c06c46e:
  (*(code *)PTR_FUN_0c06c4a0)(0);
  return;
}


