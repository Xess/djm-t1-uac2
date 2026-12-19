// ===== FUN_0c05c4b2 @ 0c05c4b2 (query 0x0C05C4B4)

void FUN_0c05c4b2(void)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0c05c528;
  *PTR_DAT_0c05c528 = 1;
  puVar1[1] = 1;
  puVar1[2] = 7;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  return;
}


// ===== FUN_0c05fa82 @ 0c05fa82 (query 0x0C05FAA2)

uint FUN_0c05fa82(int param_1,uint param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  undefined *puVar4;
  undefined *puVar5;
  uint uVar6;
  char cVar7;
  uint uVar8;
  byte bVar9;
  uint uVar10;
  undefined *puVar11;
  int iVar12;
  
  puVar5 = PTR_DAT_0c05fafc;
  param_2 = param_2 & 0xff;
  uVar10 = param_2 * 4;
  if (*(char *)(param_1 + 1) == '\0') {
    uVar6 = (uint)(char)(PTR_DAT_0c05faf4[uVar10 + 1] | PTR_DAT_0c05faf8[4]);
    bVar9 = PTR_DAT_0c05faf4[uVar10 + 2];
    cVar7 = PTR_DAT_0c05faf4[uVar10 + 3];
    uVar8 = (uint)bVar9;
    puVar11 = PTR_DAT_0c05faf8;
  }
  else {
    if (PTR_DAT_0c05fafc[uVar10] == '\x01') {
      PTR_DAT_0c05fafc[uVar10] = 0;
      bVar2 = puVar5[uVar10 + 2] | PTR_DAT_0c05faf8[4];
      bVar9 = puVar5[uVar10 + 3];
      puVar5 = PTR_DAT_0c05fb00;
      puVar11 = PTR_DAT_0c05faf8;
    }
    else {
      bVar2 = PTR_DAT_0c05fb54[uVar10 + 1] | PTR_DAT_0c05fb58[4];
      bVar9 = PTR_DAT_0c05fb54[uVar10 + 2];
      puVar5 = PTR_DAT_0c05fb54;
      puVar11 = PTR_DAT_0c05fb58;
    }
    uVar8 = (uint)bVar9;
    uVar6 = (uint)(char)bVar2;
    cVar7 = puVar5[uVar10 + 3];
    uVar10 = uVar6 & 0xf0;
    if ((byte)*PTR_DAT_0c05fb5c == uVar10) {
      switch(uVar8) {
      case 0x5b:
        uVar10 = (uint)(char)*PTR_DAT_0c05fc54;
        if (uVar10 != 1) goto LAB_0c05fc68;
        *PTR_DAT_0c05fc54 = 0;
        break;
      case 0x5c:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[4];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[4] = 0;
        break;
      case 0x5d:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[8];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[8] = 0;
        break;
      case 0x5e:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xc];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xc] = 0;
        break;
      case 0x5f:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[1];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[1] = 0;
        break;
      case 0x60:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[5];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[5] = 0;
        break;
      case 0x61:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[9];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[9] = 0;
        break;
      case 0x62:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xd];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xd] = 0;
        break;
      case 99:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[2];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[2] = 0;
        break;
      case 100:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[6];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[6] = 0;
        break;
      case 0x65:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[10];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[10] = 0;
        break;
      case 0x66:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xe];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xe] = 0;
        break;
      case 0x67:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[3];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[3] = 0;
        break;
      case 0x68:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[7];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[7] = 0;
        break;
      case 0x69:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xb];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xb] = 0;
        break;
      case 0x6a:
        uVar10 = (uint)(char)PTR_DAT_0c05fd94[0xf];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fd94[0xf] = 0;
        break;
      default:
        goto LAB_0c05fc68;
      }
      bVar9 = (byte)(uVar8 - 0x40);
      uVar8 = uVar8 - 0x40 & 0xff;
    }
  }
LAB_0c05fc68:
  puVar5 = PTR_DAT_0c05fd9c;
  if (uVar8 == (byte)*PTR_DAT_0c05fd98) {
    return uVar10;
  }
  bVar2 = puVar11[4];
  uVar10 = uVar6 & 0xff;
  if (((((*PTR_DAT_0c05fd9c != '\0') || (iVar12 = 0, *(int *)PTR_DAT_0c05fda0 != 0)) &&
       ((iVar12 = *(int *)PTR_DAT_0c05fda0, iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fda4 & 1) != 0))))
      || (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
     (((((uVar8 != 0xd && (uVar8 != 0x4d)) && (uVar8 != 0xf)) &&
       (((uVar8 != 0x4f && (uVar8 != 0x11)) &&
        ((uVar8 != 0x51 && ((uVar8 != 0x13 && (uVar8 != 0x53)))))))) &&
      ((uVar8 != 0x15 &&
       (((((uVar8 != 0x55 && (uVar8 != 0x17)) && (uVar8 != 0x57)) &&
         (((uVar8 != 0x59 && (uVar8 != 0x5b)) &&
          ((uVar8 != 0x5d && ((uVar8 != 0x5f && (uVar8 != 0x61)))))))) && (uVar8 != 99)))))))) {
    if ((((*PTR_DAT_0c05fd9c == '\0') && (iVar12 == 0)) ||
        ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fda4 & 1) == 0)))) &&
       ((uVar10 == (*PTR_DAT_0c05fdac | bVar2) && (uVar8 == 0x2f)))) {
      return 0x2f;
    }
    if (((((PTR_DAT_0c05fd9c[1] != '\0') || (iVar12 != 0)) &&
         ((iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fdb0 & 1) != 0)))) ||
        (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
       (((((((uVar8 != 0xe && (uVar8 != 0x4e)) && (uVar8 != 0x10)) &&
           ((uVar8 != 0x50 && (uVar8 != 0x12)))) && (uVar8 != 0x52)) &&
         ((uVar8 != 0x14 && (uVar8 != 0x54)))) &&
        ((((uVar8 != 0x16 && (((uVar8 != 0x56 && (uVar8 != 0x18)) && (uVar8 != 0x58)))) &&
          (((uVar8 != 0x5a && (uVar8 != 0x5c)) && (uVar8 != 0x5e)))) &&
         (((uVar8 != 0x60 && (uVar8 != 0x62)) && (uVar8 != 100)))))))) {
      if ((((PTR_DAT_0c05fd9c[1] == '\0') && (iVar12 == 0)) ||
          ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fec0 & 1) == 0)))) &&
         ((uVar10 == (*PTR_DAT_0c05fec4 | bVar2) && (uVar8 == 0x30)))) {
        return 0x30;
      }
      bVar3 = *PTR_DAT_0c05fec8;
      if (uVar10 == (bVar3 | bVar2)) {
        if (cVar7 == PTR_DAT_0c05fecc[param_2]) {
          return param_2;
        }
        PTR_DAT_0c05fecc[param_2] = cVar7;
      }
      if ((((param_2 == 1) || (param_2 == 0x1f)) || (param_2 == 0x21)) ||
         ((param_2 == 0x23 || (param_2 == 0x25)))) {
        PTR_DAT_0c05fecc[param_2] = 0;
      }
      puVar4 = PTR_DAT_0c05fed4;
      puVar11 = PTR_DAT_0c05fed0;
      if (((puVar5[0x2e] == '\0') && ((uint)bVar3 == (uVar6 & 0xf0))) &&
         ((uVar8 == 0x17 || (((uVar8 == 0x18 || (uVar8 == 0x57)) || (uVar8 == 0x58)))))) {
        cVar7 = '\x7f' - cVar7;
      }
      uVar10 = (uint)(byte)*PTR_DAT_0c05fed0 * 4;
      cVar1 = *PTR_DAT_0c05fed0;
      PTR_DAT_0c05fed4[uVar10 + 1] = (char)uVar6;
      puVar4[uVar10 + 2] = bVar9;
      puVar5 = PTR_DAT_0c05fed8;
      puVar4[uVar10 + 3] = cVar7;
      cVar7 = *puVar5;
      puVar4[uVar10] = (char)((uVar6 & 0xff) >> 4);
      *puVar11 = cVar1 + '\x01';
      *puVar5 = cVar7 + '\x04';
      return uVar10;
    }
  }
  return uVar8;
}


// ===== FUN_0c05fa82 @ 0c05fa82 (query 0x0C05FAD6)

uint FUN_0c05fa82(int param_1,uint param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  undefined *puVar4;
  undefined *puVar5;
  uint uVar6;
  char cVar7;
  uint uVar8;
  byte bVar9;
  uint uVar10;
  undefined *puVar11;
  int iVar12;
  
  puVar5 = PTR_DAT_0c05fafc;
  param_2 = param_2 & 0xff;
  uVar10 = param_2 * 4;
  if (*(char *)(param_1 + 1) == '\0') {
    uVar6 = (uint)(char)(PTR_DAT_0c05faf4[uVar10 + 1] | PTR_DAT_0c05faf8[4]);
    bVar9 = PTR_DAT_0c05faf4[uVar10 + 2];
    cVar7 = PTR_DAT_0c05faf4[uVar10 + 3];
    uVar8 = (uint)bVar9;
    puVar11 = PTR_DAT_0c05faf8;
  }
  else {
    if (PTR_DAT_0c05fafc[uVar10] == '\x01') {
      PTR_DAT_0c05fafc[uVar10] = 0;
      bVar2 = puVar5[uVar10 + 2] | PTR_DAT_0c05faf8[4];
      bVar9 = puVar5[uVar10 + 3];
      puVar5 = PTR_DAT_0c05fb00;
      puVar11 = PTR_DAT_0c05faf8;
    }
    else {
      bVar2 = PTR_DAT_0c05fb54[uVar10 + 1] | PTR_DAT_0c05fb58[4];
      bVar9 = PTR_DAT_0c05fb54[uVar10 + 2];
      puVar5 = PTR_DAT_0c05fb54;
      puVar11 = PTR_DAT_0c05fb58;
    }
    uVar8 = (uint)bVar9;
    uVar6 = (uint)(char)bVar2;
    cVar7 = puVar5[uVar10 + 3];
    uVar10 = uVar6 & 0xf0;
    if ((byte)*PTR_DAT_0c05fb5c == uVar10) {
      switch(uVar8) {
      case 0x5b:
        uVar10 = (uint)(char)*PTR_DAT_0c05fc54;
        if (uVar10 != 1) goto LAB_0c05fc68;
        *PTR_DAT_0c05fc54 = 0;
        break;
      case 0x5c:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[4];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[4] = 0;
        break;
      case 0x5d:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[8];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[8] = 0;
        break;
      case 0x5e:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xc];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xc] = 0;
        break;
      case 0x5f:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[1];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[1] = 0;
        break;
      case 0x60:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[5];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[5] = 0;
        break;
      case 0x61:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[9];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[9] = 0;
        break;
      case 0x62:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xd];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xd] = 0;
        break;
      case 99:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[2];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[2] = 0;
        break;
      case 100:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[6];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[6] = 0;
        break;
      case 0x65:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[10];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[10] = 0;
        break;
      case 0x66:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xe];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xe] = 0;
        break;
      case 0x67:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[3];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[3] = 0;
        break;
      case 0x68:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[7];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[7] = 0;
        break;
      case 0x69:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xb];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xb] = 0;
        break;
      case 0x6a:
        uVar10 = (uint)(char)PTR_DAT_0c05fd94[0xf];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fd94[0xf] = 0;
        break;
      default:
        goto LAB_0c05fc68;
      }
      bVar9 = (byte)(uVar8 - 0x40);
      uVar8 = uVar8 - 0x40 & 0xff;
    }
  }
LAB_0c05fc68:
  puVar5 = PTR_DAT_0c05fd9c;
  if (uVar8 == (byte)*PTR_DAT_0c05fd98) {
    return uVar10;
  }
  bVar2 = puVar11[4];
  uVar10 = uVar6 & 0xff;
  if (((((*PTR_DAT_0c05fd9c != '\0') || (iVar12 = 0, *(int *)PTR_DAT_0c05fda0 != 0)) &&
       ((iVar12 = *(int *)PTR_DAT_0c05fda0, iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fda4 & 1) != 0))))
      || (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
     (((((uVar8 != 0xd && (uVar8 != 0x4d)) && (uVar8 != 0xf)) &&
       (((uVar8 != 0x4f && (uVar8 != 0x11)) &&
        ((uVar8 != 0x51 && ((uVar8 != 0x13 && (uVar8 != 0x53)))))))) &&
      ((uVar8 != 0x15 &&
       (((((uVar8 != 0x55 && (uVar8 != 0x17)) && (uVar8 != 0x57)) &&
         (((uVar8 != 0x59 && (uVar8 != 0x5b)) &&
          ((uVar8 != 0x5d && ((uVar8 != 0x5f && (uVar8 != 0x61)))))))) && (uVar8 != 99)))))))) {
    if ((((*PTR_DAT_0c05fd9c == '\0') && (iVar12 == 0)) ||
        ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fda4 & 1) == 0)))) &&
       ((uVar10 == (*PTR_DAT_0c05fdac | bVar2) && (uVar8 == 0x2f)))) {
      return 0x2f;
    }
    if (((((PTR_DAT_0c05fd9c[1] != '\0') || (iVar12 != 0)) &&
         ((iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fdb0 & 1) != 0)))) ||
        (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
       (((((((uVar8 != 0xe && (uVar8 != 0x4e)) && (uVar8 != 0x10)) &&
           ((uVar8 != 0x50 && (uVar8 != 0x12)))) && (uVar8 != 0x52)) &&
         ((uVar8 != 0x14 && (uVar8 != 0x54)))) &&
        ((((uVar8 != 0x16 && (((uVar8 != 0x56 && (uVar8 != 0x18)) && (uVar8 != 0x58)))) &&
          (((uVar8 != 0x5a && (uVar8 != 0x5c)) && (uVar8 != 0x5e)))) &&
         (((uVar8 != 0x60 && (uVar8 != 0x62)) && (uVar8 != 100)))))))) {
      if ((((PTR_DAT_0c05fd9c[1] == '\0') && (iVar12 == 0)) ||
          ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fec0 & 1) == 0)))) &&
         ((uVar10 == (*PTR_DAT_0c05fec4 | bVar2) && (uVar8 == 0x30)))) {
        return 0x30;
      }
      bVar3 = *PTR_DAT_0c05fec8;
      if (uVar10 == (bVar3 | bVar2)) {
        if (cVar7 == PTR_DAT_0c05fecc[param_2]) {
          return param_2;
        }
        PTR_DAT_0c05fecc[param_2] = cVar7;
      }
      if ((((param_2 == 1) || (param_2 == 0x1f)) || (param_2 == 0x21)) ||
         ((param_2 == 0x23 || (param_2 == 0x25)))) {
        PTR_DAT_0c05fecc[param_2] = 0;
      }
      puVar4 = PTR_DAT_0c05fed4;
      puVar11 = PTR_DAT_0c05fed0;
      if (((puVar5[0x2e] == '\0') && ((uint)bVar3 == (uVar6 & 0xf0))) &&
         ((uVar8 == 0x17 || (((uVar8 == 0x18 || (uVar8 == 0x57)) || (uVar8 == 0x58)))))) {
        cVar7 = '\x7f' - cVar7;
      }
      uVar10 = (uint)(byte)*PTR_DAT_0c05fed0 * 4;
      cVar1 = *PTR_DAT_0c05fed0;
      PTR_DAT_0c05fed4[uVar10 + 1] = (char)uVar6;
      puVar4[uVar10 + 2] = bVar9;
      puVar5 = PTR_DAT_0c05fed8;
      puVar4[uVar10 + 3] = cVar7;
      cVar7 = *puVar5;
      puVar4[uVar10] = (char)((uVar6 & 0xff) >> 4);
      *puVar11 = cVar1 + '\x01';
      *puVar5 = cVar7 + '\x04';
      return uVar10;
    }
  }
  return uVar8;
}


// ===== FUN_0c05fa82 @ 0c05fa82 (query 0x0C05FB0A)

uint FUN_0c05fa82(int param_1,uint param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  undefined *puVar4;
  undefined *puVar5;
  uint uVar6;
  char cVar7;
  uint uVar8;
  byte bVar9;
  uint uVar10;
  undefined *puVar11;
  int iVar12;
  
  puVar5 = PTR_DAT_0c05fafc;
  param_2 = param_2 & 0xff;
  uVar10 = param_2 * 4;
  if (*(char *)(param_1 + 1) == '\0') {
    uVar6 = (uint)(char)(PTR_DAT_0c05faf4[uVar10 + 1] | PTR_DAT_0c05faf8[4]);
    bVar9 = PTR_DAT_0c05faf4[uVar10 + 2];
    cVar7 = PTR_DAT_0c05faf4[uVar10 + 3];
    uVar8 = (uint)bVar9;
    puVar11 = PTR_DAT_0c05faf8;
  }
  else {
    if (PTR_DAT_0c05fafc[uVar10] == '\x01') {
      PTR_DAT_0c05fafc[uVar10] = 0;
      bVar2 = puVar5[uVar10 + 2] | PTR_DAT_0c05faf8[4];
      bVar9 = puVar5[uVar10 + 3];
      puVar5 = PTR_DAT_0c05fb00;
      puVar11 = PTR_DAT_0c05faf8;
    }
    else {
      bVar2 = PTR_DAT_0c05fb54[uVar10 + 1] | PTR_DAT_0c05fb58[4];
      bVar9 = PTR_DAT_0c05fb54[uVar10 + 2];
      puVar5 = PTR_DAT_0c05fb54;
      puVar11 = PTR_DAT_0c05fb58;
    }
    uVar8 = (uint)bVar9;
    uVar6 = (uint)(char)bVar2;
    cVar7 = puVar5[uVar10 + 3];
    uVar10 = uVar6 & 0xf0;
    if ((byte)*PTR_DAT_0c05fb5c == uVar10) {
      switch(uVar8) {
      case 0x5b:
        uVar10 = (uint)(char)*PTR_DAT_0c05fc54;
        if (uVar10 != 1) goto LAB_0c05fc68;
        *PTR_DAT_0c05fc54 = 0;
        break;
      case 0x5c:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[4];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[4] = 0;
        break;
      case 0x5d:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[8];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[8] = 0;
        break;
      case 0x5e:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xc];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xc] = 0;
        break;
      case 0x5f:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[1];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[1] = 0;
        break;
      case 0x60:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[5];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[5] = 0;
        break;
      case 0x61:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[9];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[9] = 0;
        break;
      case 0x62:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xd];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xd] = 0;
        break;
      case 99:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[2];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[2] = 0;
        break;
      case 100:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[6];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[6] = 0;
        break;
      case 0x65:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[10];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[10] = 0;
        break;
      case 0x66:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xe];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xe] = 0;
        break;
      case 0x67:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[3];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[3] = 0;
        break;
      case 0x68:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[7];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[7] = 0;
        break;
      case 0x69:
        uVar10 = (uint)(char)PTR_DAT_0c05fc54[0xb];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fc54[0xb] = 0;
        break;
      case 0x6a:
        uVar10 = (uint)(char)PTR_DAT_0c05fd94[0xf];
        if (uVar10 != 1) goto LAB_0c05fc68;
        uVar10 = 0;
        PTR_DAT_0c05fd94[0xf] = 0;
        break;
      default:
        goto LAB_0c05fc68;
      }
      bVar9 = (byte)(uVar8 - 0x40);
      uVar8 = uVar8 - 0x40 & 0xff;
    }
  }
LAB_0c05fc68:
  puVar5 = PTR_DAT_0c05fd9c;
  if (uVar8 == (byte)*PTR_DAT_0c05fd98) {
    return uVar10;
  }
  bVar2 = puVar11[4];
  uVar10 = uVar6 & 0xff;
  if (((((*PTR_DAT_0c05fd9c != '\0') || (iVar12 = 0, *(int *)PTR_DAT_0c05fda0 != 0)) &&
       ((iVar12 = *(int *)PTR_DAT_0c05fda0, iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fda4 & 1) != 0))))
      || (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
     (((((uVar8 != 0xd && (uVar8 != 0x4d)) && (uVar8 != 0xf)) &&
       (((uVar8 != 0x4f && (uVar8 != 0x11)) &&
        ((uVar8 != 0x51 && ((uVar8 != 0x13 && (uVar8 != 0x53)))))))) &&
      ((uVar8 != 0x15 &&
       (((((uVar8 != 0x55 && (uVar8 != 0x17)) && (uVar8 != 0x57)) &&
         (((uVar8 != 0x59 && (uVar8 != 0x5b)) &&
          ((uVar8 != 0x5d && ((uVar8 != 0x5f && (uVar8 != 0x61)))))))) && (uVar8 != 99)))))))) {
    if ((((*PTR_DAT_0c05fd9c == '\0') && (iVar12 == 0)) ||
        ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fda4 & 1) == 0)))) &&
       ((uVar10 == (*PTR_DAT_0c05fdac | bVar2) && (uVar8 == 0x2f)))) {
      return 0x2f;
    }
    if (((((PTR_DAT_0c05fd9c[1] != '\0') || (iVar12 != 0)) &&
         ((iVar12 != 1 || ((*(uint *)PTR_DAT_0c05fdb0 & 1) != 0)))) ||
        (uVar10 != (*PTR_DAT_0c05fda8 | bVar2))) ||
       (((((((uVar8 != 0xe && (uVar8 != 0x4e)) && (uVar8 != 0x10)) &&
           ((uVar8 != 0x50 && (uVar8 != 0x12)))) && (uVar8 != 0x52)) &&
         ((uVar8 != 0x14 && (uVar8 != 0x54)))) &&
        ((((uVar8 != 0x16 && (((uVar8 != 0x56 && (uVar8 != 0x18)) && (uVar8 != 0x58)))) &&
          (((uVar8 != 0x5a && (uVar8 != 0x5c)) && (uVar8 != 0x5e)))) &&
         (((uVar8 != 0x60 && (uVar8 != 0x62)) && (uVar8 != 100)))))))) {
      if ((((PTR_DAT_0c05fd9c[1] == '\0') && (iVar12 == 0)) ||
          ((iVar12 == 1 && ((*(uint *)PTR_DAT_0c05fec0 & 1) == 0)))) &&
         ((uVar10 == (*PTR_DAT_0c05fec4 | bVar2) && (uVar8 == 0x30)))) {
        return 0x30;
      }
      bVar3 = *PTR_DAT_0c05fec8;
      if (uVar10 == (bVar3 | bVar2)) {
        if (cVar7 == PTR_DAT_0c05fecc[param_2]) {
          return param_2;
        }
        PTR_DAT_0c05fecc[param_2] = cVar7;
      }
      if ((((param_2 == 1) || (param_2 == 0x1f)) || (param_2 == 0x21)) ||
         ((param_2 == 0x23 || (param_2 == 0x25)))) {
        PTR_DAT_0c05fecc[param_2] = 0;
      }
      puVar4 = PTR_DAT_0c05fed4;
      puVar11 = PTR_DAT_0c05fed0;
      if (((puVar5[0x2e] == '\0') && ((uint)bVar3 == (uVar6 & 0xf0))) &&
         ((uVar8 == 0x17 || (((uVar8 == 0x18 || (uVar8 == 0x57)) || (uVar8 == 0x58)))))) {
        cVar7 = '\x7f' - cVar7;
      }
      uVar10 = (uint)(byte)*PTR_DAT_0c05fed0 * 4;
      cVar1 = *PTR_DAT_0c05fed0;
      PTR_DAT_0c05fed4[uVar10 + 1] = (char)uVar6;
      puVar4[uVar10 + 2] = bVar9;
      puVar5 = PTR_DAT_0c05fed8;
      puVar4[uVar10 + 3] = cVar7;
      cVar7 = *puVar5;
      puVar4[uVar10] = (char)((uVar6 & 0xff) >> 4);
      *puVar11 = cVar1 + '\x01';
      *puVar5 = cVar7 + '\x04';
      return uVar10;
    }
  }
  return uVar8;
}


// ===== FUN_fff8870a @ fff8870a (query 0xFFF88740)

void FUN_fff8870a(undefined4 param_1)

{
  byte bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined2 uVar8;
  int iVar6;
  undefined4 uVar7;
  char cVar9;
  int iVar10;
  int iVar11;
  short sVar12;
  int iVar13;
  char cVar16;
  int *piVar14;
  float *pfVar15;
  float *pfVar17;
  float *pfVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  char *pcVar22;
  undefined *puVar23;
  int iVar24;
  char *pcVar25;
  undefined *puVar26;
  int iVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  float fVar33;
  float fVar34;
  float fVar35;
  undefined *apuStack_20050 [32768];
  undefined *local_50 [4];
  undefined *puStack_40;
  undefined4 uStack_3c;
  undefined *puStack_38;
  char *pcStack_34;
  
  puStack_40 = PTR_DAT_fff888d0;
  local_50[0] = *(undefined **)PTR_DAT_fff888d4;
  local_50[1] = *(undefined **)(PTR_DAT_fff888d4 + 4);
  local_50[2] = *(undefined **)PTR_DAT_fff888d8;
  local_50[3] = *(undefined **)(PTR_DAT_fff888d8 + 4);
  uStack_3c = param_1;
  uVar8 = (*(code *)PTR_FUN_fff888dc)();
  puVar2 = PTR_FUN_fff888e4;
  puVar23 = PTR_DAT_fff888e0;
  *(undefined2 *)PTR_DAT_fff888e0 = uVar8;
  uVar8 = (*(code *)puVar2)();
  puVar26 = PTR_DAT_fff888ec;
  puVar2 = PTR_DAT_fff888e8;
  *(undefined2 *)(puVar23 + 2) = uVar8;
  puVar23 = PTR_DAT_fff888f0;
  bVar1 = puVar2[1];
  cVar9 = *puVar26;
  *(ushort *)PTR_DAT_fff888f0 = (ushort)(byte)*puVar2;
  *(ushort *)(puVar23 + 2) = (ushort)bVar1;
  pcVar22 = PTR_DAT_fff888f8;
  fVar35 = DAT_fff888c8;
  puStack_38 = PTR_DAT_fff888f4;
  puVar23 = PTR_DAT_fff888f4 + 0x100;
  if (cVar9 != '\0') {
    iVar20 = 0;
    *puVar26 = 0;
    puVar2 = PTR_DAT_fff88904;
    iVar24 = 0;
    iVar19 = 2;
    puVar26 = PTR_DAT_fff88900;
    fVar34 = DAT_fff888fc;
    do {
      sVar12 = *(short *)(PTR_DAT_fff888e0 + iVar20);
      if (sVar12 == 1) {
        *puVar26 = 6;
      }
      else if (sVar12 == 0) {
        *puVar26 = 3;
      }
      else if (sVar12 == 2) {
        *puVar26 = 9;
      }
      puVar3 = PTR_DAT_fff888f0;
      *(short *)(PTR_DAT_fff88908 + iVar20) = sVar12;
      iVar24 = (int)(short)iVar24;
      PTR_DAT_fff8890c[iVar24] = (char)*(undefined2 *)(puVar3 + iVar20);
      *(undefined2 *)(puVar2 + iVar20) = 0;
      puVar4 = PTR_DAT_fff88918;
      puVar3 = PTR_DAT_fff88914;
      iVar6 = iVar24 * 4;
      iVar24 = iVar24 + 1;
      *(float *)(PTR_DAT_fff88910 + iVar6) = fVar35;
      iVar20 = iVar20 + 2;
      *(float *)(puVar3 + iVar6) = fVar35;
      puVar3 = PTR_FUN_fff8891c;
      puVar26 = puVar26 + 1;
      *(float *)(puVar4 + iVar6) = fVar34;
      uVar7 = (*(code *)puVar3)();
      *(undefined4 *)PTR_DAT_fff88920 = uVar7;
      puVar3 = PTR_DAT_fff88928;
      *(undefined2 *)PTR_DAT_fff88924 = 0;
      puVar5 = PTR_DAT_fff88930;
      puVar4 = PTR_DAT_fff8892c;
      iVar19 = iVar19 + -1;
      *(undefined4 *)puVar3 = uVar7;
      *(float *)puVar4 = fVar35;
      *(float *)puVar5 = fVar34;
    } while (iVar19 != 0);
  }
  iVar20 = 0;
  pcStack_34 = PTR_DAT_fff88938;
  iVar19 = 2;
  fVar35 = DAT_fff888fc;
  fVar34 = DAT_fff888c8;
  fVar29 = DAT_fff8893c;
  fVar33 = DAT_fff888cc;
  do {
    puVar4 = PTR_DAT_fff88ba8;
    puVar3 = PTR_DAT_fff88ba4;
    puVar26 = PTR_DAT_fff88b9c;
    puVar2 = PTR_DAT_fff88904;
    iVar20 = (int)(short)iVar20;
    iVar21 = iVar20 * 2;
    iVar24 = (int)(char)PTR_DAT_fff88900[iVar20];
    sVar12 = *(short *)(PTR_DAT_fff888e0 + iVar21);
    iVar6 = iVar20 * 4;
    if (sVar12 != *(short *)(PTR_DAT_fff88908 + iVar21)) {
      if (sVar12 == 0) {
        if ((iVar24 == 0) || (iVar24 == 8)) {
          *(undefined2 *)(PTR_DAT_fff88904 + iVar21) = 5;
          puVar2 = PTR_DAT_fff88900;
          iVar24 = 3;
          *(undefined4 *)(PTR_DAT_fff88910 + iVar6) = DAT_fff88934;
          puVar2[iVar20] = 3;
        }
        else if (iVar24 == 6) {
          *(undefined2 *)(PTR_DAT_fff88904 + iVar21) = 5;
          *(undefined4 *)(PTR_DAT_fff88910 + iVar6) = DAT_fff88940;
          iVar24 = 5;
          PTR_DAT_fff88900[iVar20] = 5;
          *pcStack_34 = '\x01';
        }
        else if (iVar24 == 7) {
          *(undefined4 *)(PTR_DAT_fff88918 + iVar6) = DAT_fff88944;
          pcVar22[iVar20] = 0;
          *(undefined2 *)(puVar2 + iVar21) = 0x2d;
          puVar2 = PTR_DAT_fff88900;
          iVar24 = 4;
          *(float *)(PTR_DAT_fff88910 + iVar6) = fVar34;
          puVar2[iVar20] = 4;
        }
        else if ((iVar24 == 2) || (iVar24 == 0xb)) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          puVar2 = PTR_DAT_fff88ba8;
          iVar24 = 0xc;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88ba0;
          puVar2[iVar20] = 0xc;
        }
        else if (iVar24 == 9) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88bac;
          iVar24 = 0xe;
          PTR_DAT_fff88ba8[iVar20] = 0xe;
          *pcStack_34 = '\x01';
        }
        else if (iVar24 == 10) {
          iVar24 = 0xd;
          *(undefined4 *)(PTR_DAT_fff88bb4 + iVar6) = DAT_fff88bb0;
          pcVar22[iVar20] = 0;
          *(undefined2 *)(puVar26 + iVar21) = 0x2d;
          *(float *)(puVar3 + iVar6) = fVar34;
          puVar4[iVar20] = 0xd;
        }
      }
      else if (sVar12 == 1) {
        if (((iVar24 == 1) || (iVar24 == 2)) || ((iVar24 == 5 || (iVar24 == 0xe)))) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88ba0;
LAB_fff88a32:
          iVar24 = 6;
          PTR_DAT_fff88ba8[iVar20] = 6;
        }
        else if (iVar24 == 3) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          puVar2 = PTR_DAT_fff88ba8;
          iVar24 = 8;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88bac;
          puVar2[iVar20] = 8;
        }
        else if ((iVar24 == 4) || (iVar24 == 0xd)) {
          *(float *)(PTR_DAT_fff88bb4 + iVar6) = fVar35;
          puVar3 = PTR_DAT_fff88ba8;
          puVar26 = PTR_DAT_fff88ba4;
          puVar2 = PTR_DAT_fff88b9c;
          iVar24 = 7;
          pcVar22[iVar20] = 0;
          *(undefined2 *)(puVar2 + iVar21) = 0x2d;
          *(float *)(puVar26 + iVar6) = fVar34;
          puVar3[iVar20] = 7;
          *pcStack_34 = '\0';
        }
        else if (iVar24 == 0xc) goto LAB_fff88a32;
      }
      else if (sVar12 == 2) {
        if ((((iVar24 == 0) || (iVar24 == 1)) || (iVar24 == 5)) || (iVar24 == 0xe)) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88ba0;
LAB_fff88ac6:
          iVar24 = 9;
          PTR_DAT_fff88ba8[iVar20] = 9;
        }
        else if (iVar24 == 0xc) {
          *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
          puVar2 = PTR_DAT_fff88ba8;
          iVar24 = 0xb;
          *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88bac;
          puVar2[iVar20] = 0xb;
        }
        else if ((iVar24 == 4) || (iVar24 == 0xd)) {
          cVar9 = '\x01' - (char)*(undefined2 *)(PTR_DAT_fff888f0 + iVar21);
          *pcStack_34 = cVar9;
          puVar3 = PTR_DAT_fff88ba8;
          puVar26 = PTR_DAT_fff88ba4;
          puVar2 = PTR_DAT_fff88b9c;
          iVar24 = 10;
          *(undefined **)(PTR_DAT_fff88bb4 + iVar6) = local_50[cVar9 + 2];
          *(undefined2 *)(puVar2 + iVar21) = 0x2d;
          *(float *)(puVar26 + iVar6) = fVar34;
          puVar3[iVar20] = 10;
        }
        else if (iVar24 == 3) goto LAB_fff88ac6;
      }
    }
    puVar2 = PTR_DAT_fff88bb4;
    cVar9 = (char)*(ushort *)(PTR_DAT_fff88bb8 + iVar21);
    if (*(ushort *)(PTR_DAT_fff88bb8 + iVar21) != (ushort)(byte)PTR_DAT_fff88bbc[iVar20]) {
      if (((iVar24 == 2) || (iVar24 == 0xb)) || (iVar24 == 0x11)) {
        *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
        puVar2 = PTR_DAT_fff88ba8;
        iVar24 = 0xf;
        *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88ba0;
        puVar2[iVar20] = 0xf;
      }
      else if ((iVar24 == 10) || (iVar24 == 0x10)) {
        cVar16 = '\x01' - cVar9;
        puVar26 = local_50[cVar16 + 2];
        *pcStack_34 = cVar16;
        iVar24 = 0x10;
        *(undefined **)(puVar2 + iVar6) = puVar26;
        puVar26 = PTR_DAT_fff88ba8;
        puVar2 = PTR_DAT_fff88ba4;
        *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 0x2d;
        *(float *)(puVar2 + iVar6) = fVar34;
        puVar26[iVar20] = 0x10;
      }
      else if (iVar24 == 0xf) {
        *(undefined2 *)(PTR_DAT_fff88b9c + iVar21) = 5;
        puVar2 = PTR_DAT_fff88ba8;
        iVar24 = 0x11;
        *(undefined4 *)(PTR_DAT_fff88ba4 + iVar6) = DAT_fff88bac;
        puVar2[iVar20] = 0x11;
      }
    }
    puVar2 = PTR_DAT_fff88b9c;
    if ((iVar24 < 3) ||
       (sVar12 = *(short *)(PTR_DAT_fff88b9c + iVar21),
       *(short *)(PTR_DAT_fff88b9c + iVar21) = sVar12 + -1, puVar3 = PTR_DAT_fff88e8c,
       puVar26 = PTR_DAT_fff88e7c, -1 < (short)(sVar12 + -1))) goto switchD_fff88b96_default;
    switch(iVar24) {
    case 3:
    case 0xc:
      *(undefined4 *)(PTR_DAT_fff88e78 + iVar6) = DAT_fff88e74;
      puVar26 = PTR_DAT_fff88e7c;
      pcVar22[iVar20] = 0;
      *(undefined2 *)(puVar2 + iVar21) = 0x2c;
      *(float *)(puVar26 + iVar6) = fVar34;
      goto LAB_fff88cae;
    case 4:
    case 0xd:
      *(undefined2 *)(puVar2 + iVar21) = 4;
      *(undefined4 *)(PTR_DAT_fff88e7c + iVar6) = DAT_fff88e80;
      *pcStack_34 = '\x01';
      goto LAB_fff88cae;
    case 5:
    case 0xe:
      PTR_DAT_fff88e84[iVar20] = 1;
      break;
    case 6:
      *(float *)(PTR_DAT_fff88e78 + iVar6) = fVar35;
      puVar3 = PTR_DAT_fff88e84;
      puVar26 = PTR_DAT_fff88e7c;
      *(undefined2 *)(puVar2 + iVar21) = 0x2c;
      pcVar22[iVar20] = 0;
      *(float *)(puVar26 + iVar6) = fVar34;
      puVar3[iVar20] = 7;
      *pcStack_34 = '\0';
      break;
    case 7:
    case 0x10:
      *(undefined2 *)(puVar2 + iVar21) = 4;
      *(undefined4 *)(PTR_DAT_fff88e7c + iVar6) = DAT_fff88e80;
      goto LAB_fff88cae;
    case 8:
      PTR_DAT_fff88e84[iVar20] = 0;
      break;
    case 9:
      *(undefined2 *)(puVar2 + iVar21) = 0x2c;
      *(float *)(puVar26 + iVar6) = fVar34;
      puVar2 = PTR_DAT_fff88e84;
      *(float *)(PTR_DAT_fff88e88 + iVar6) = fVar34;
      puVar2[iVar20] = 10;
      *pcStack_34 = '\0';
      break;
    case 10:
      pcVar22[iVar20] = 1;
      *(undefined2 *)(puVar2 + iVar21) = 4;
      cVar9 = '\x01' - cVar9;
      *(undefined4 *)(PTR_DAT_fff88e7c + iVar6) = DAT_fff88e80;
      *pcStack_34 = cVar9;
      *(undefined **)(PTR_DAT_fff88e78 + iVar6) = local_50[cVar9 + 2];
LAB_fff88cae:
      PTR_DAT_fff88e84[iVar20] = (char)iVar24 + '\x01';
      break;
    case 0xb:
    case 0x11:
      PTR_DAT_fff88e84[iVar20] = 2;
      break;
    case 0xf:
      (*(code *)local_50[iVar20])();
      puVar2 = PTR_DAT_fff88e78;
      cVar9 = '\x01' - (char)*(undefined2 *)(puVar3 + iVar21);
      puVar26 = local_50[cVar9 + 2];
      *pcStack_34 = cVar9;
      *(undefined **)(puVar2 + iVar6) = puVar26;
      puVar26 = PTR_DAT_fff88e84;
      puVar2 = PTR_DAT_fff88e7c;
      *(undefined2 *)(PTR_DAT_fff88e90 + iVar21) = 0x2c;
      *(float *)(puVar2 + iVar6) = fVar34;
      puVar26[iVar20] = 0x10;
    }
switchD_fff88b96_default:
    iVar27 = (iVar20 + 1) * 0x100;
    iVar24 = iVar20 * 0x100 + (uint)(byte)*PTR_DAT_fff88e94 * 0x300;
    piVar14 = (int *)(puStack_40 + iVar24);
    pfVar17 = (float *)(puStack_38 + iVar27);
    iVar13 = 0x20;
    do {
      iVar10 = *piVar14;
      iVar13 = iVar13 + -1;
      iVar11 = piVar14[1];
      piVar14 = piVar14 + 2;
      *pfVar17 = (float)(iVar10 << 8) * fVar33;
      pfVar17[1] = (float)(iVar11 << 8) * fVar33;
      pfVar17 = pfVar17 + 2;
    } while (iVar13 != 0);
    pfVar17 = (float *)(puStack_38 + iVar27);
    iVar13 = 0x20;
    fVar28 = *(float *)(PTR_DAT_fff88e88 + iVar6);
    fVar30 = *(float *)(PTR_DAT_fff88e7c + iVar6);
    piVar14 = (int *)(puStack_40 + iVar24);
    do {
      fVar28 = fVar28 + fVar30;
      if (fVar28 <= fVar35) {
        if (fVar28 < fVar34) {
          fVar28 = fVar34;
        }
      }
      else {
        fVar28 = fVar35;
      }
      fVar31 = *pfVar17;
      iVar13 = iVar13 + -1;
      *pfVar17 = fVar31 * fVar28;
      fVar32 = pfVar17[1] * fVar28;
      pfVar17[1] = fVar32;
      pfVar17 = pfVar17 + 2;
      *piVar14 = (int)(fVar31 * fVar28 * fVar29);
      piVar14[1] = (int)(fVar32 * fVar29);
      piVar14 = piVar14 + 2;
    } while (iVar13 != 0);
    *(float *)(PTR_DAT_fff88e88 + iVar6) = fVar28;
    (*(code *)PTR_FUN_fff88e98)(puStack_40 + iVar24,1,iVar20);
    iVar24 = 0x20;
    pfVar17 = (float *)(puStack_38 + iVar27);
    fVar28 = *(float *)(PTR_DAT_fff88e78 + iVar6);
    do {
      iVar24 = iVar24 + -1;
      *pfVar17 = *pfVar17 * fVar28;
      pfVar17[1] = pfVar17[1] * fVar28;
      puVar2 = PTR_DAT_fff88ea4;
      pfVar17 = pfVar17 + 2;
    } while (iVar24 != 0);
    iVar19 = iVar19 + -1;
    uVar8 = *(undefined2 *)(PTR_DAT_fff88e8c + iVar21);
    *(undefined2 *)(PTR_DAT_fff88ea0 + iVar21) = *(undefined2 *)(PTR_DAT_fff88e9c + iVar21);
    puVar2[iVar20] = (char)uVar8;
    iVar20 = iVar20 + 1;
    pcStack_34 = pcStack_34 + 1;
  } while (iVar19 != 0);
  (*(code *)PTR_FUN_fff88ea8)();
  iVar19 = (*(code *)PTR_FUN_fff88eac)();
  puVar26 = puStack_40;
  iVar20 = *(int *)PTR_DAT_fff88eb0;
  *(int *)PTR_DAT_fff88eb4 = iVar19;
  puVar2 = PTR_DAT_fff88eb8;
  if ((iVar20 != iVar19) && (*(short *)PTR_DAT_fff88eb8 == 0)) {
    *(undefined4 *)PTR_DAT_fff88ec0 = DAT_fff88ebc;
    *(undefined2 *)puVar2 = 10;
  }
  iVar19 = 2;
  if (iVar20 == 0) {
    iVar20 = 0;
    do {
      if (*pcVar22 != '\0') {
        FUN_fff886de(fVar35,puVar26 + (uint)(byte)*PTR_DAT_fff88e94 * 0x300 + iVar20,puVar23);
      }
      iVar19 = iVar19 + -1;
      iVar20 = iVar20 + 0x100;
      puVar23 = puVar23 + 0x100;
      pcVar22 = pcVar22 + 1;
    } while (iVar19 != 0);
  }
  else {
    pcVar25 = pcVar22;
    do {
      if (*pcVar25 != '\0') {
        FUN_fff886ca(puVar23);
      }
      iVar19 = iVar19 + -1;
      puVar23 = puVar23 + 0x100;
      pcVar25 = pcVar25 + 1;
    } while (iVar19 != 0);
    if ((*pcVar22 != '\0') || (pcVar22[1] != '\0')) {
      puStack_40 = puStack_40 + (uint)(byte)*PTR_DAT_fff88fd8 * 0x300;
      FUN_fff886de(DAT_fff88fdc,puStack_40,puStack_38 + 0x500);
      goto LAB_fff88ee4;
    }
  }
  FUN_fff886ca(puStack_38 + 0x500);
LAB_fff88ee4:
  puVar2 = PTR_DAT_fff88fe4;
  puVar23 = PTR_DAT_fff88fe0;
  pfVar17 = (float *)(puStack_38 + 0x500);
  iVar19 = 0x20;
  pfVar15 = (float *)(puStack_38 + 0x100);
  pfVar18 = (float *)(puStack_38 + 0x200);
  fVar29 = *(float *)PTR_DAT_fff88fe0;
  fVar33 = *(float *)PTR_DAT_fff88fe4;
  do {
    fVar33 = fVar33 + fVar29;
    iVar19 = iVar19 + -1;
    *pfVar15 = *pfVar15 * fVar33;
    pfVar15[1] = pfVar15[1] * fVar33;
    pfVar15 = pfVar15 + 2;
    *pfVar18 = *pfVar18 * fVar33;
    pfVar18[1] = pfVar18[1] * fVar33;
    pfVar18 = pfVar18 + 2;
    *pfVar17 = *pfVar17 * fVar33;
    pfVar17[1] = pfVar17[1] * fVar33;
    puVar26 = PTR_DAT_fff88fe8;
    pfVar17 = pfVar17 + 2;
  } while (iVar19 != 0);
  sVar12 = *(short *)PTR_DAT_fff88fe8;
  *(float *)puVar2 = fVar33;
  if (0 < sVar12) {
    sVar12 = sVar12 + -1;
    *(short *)puVar26 = sVar12;
  }
  uVar7 = DAT_fff88ff0;
  if (sVar12 == 0) {
    *(float *)puVar23 = fVar34;
    *(float *)puVar2 = fVar35;
  }
  else if (sVar12 == 5) {
    *(undefined4 *)PTR_DAT_fff88ff4 = *(undefined4 *)PTR_DAT_fff88fec;
    *(undefined4 *)PTR_DAT_fff88fe0 = uVar7;
    *(undefined4 *)PTR_DAT_fff88fe4 = DAT_fff88ff8;
  }
  return;
}


// ===== FUN_fff88678 @ fff88678 (query 0xFFF88678)

char FUN_fff88678(void)

{
  char cVar1;
  
  cVar1 = *PTR_DAT_fff888c0;
  if (cVar1 == '\x02') {
    *PTR_DAT_fff888c4 = 3;
  }
  else if (cVar1 == '\x03') {
    *PTR_DAT_fff888c4 = 4;
  }
  else if (cVar1 == '\x04') {
    *PTR_DAT_fff888c4 = 5;
  }
  else if (cVar1 == '\x05') {
    *PTR_DAT_fff888c4 = 6;
  }
  else if (cVar1 == '\x06') {
    *PTR_DAT_fff888c4 = 1;
  }
  else if (cVar1 == '\a') {
    *PTR_DAT_fff888c4 = 7;
  }
  return cVar1;
}


