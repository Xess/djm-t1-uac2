// ===== FUN_0c02f042 @ 0c02f042 (query 0x0C02F042)

void FUN_0c02f042(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  int iVar13;
  char cVar14;
  undefined *puVar15;
  undefined1 uVar16;
  undefined *puVar17;
  undefined4 uVar18;
  int iVar19;
  
  puVar2 = PTR_DAT_0c02f178;
  uVar18 = uRam0c02f174;
  puVar1 = PTR_DAT_0c02f170;
  *(undefined4 *)PTR_DAT_0c02f16c = 0;
  *(undefined4 *)puVar1 = 0;
  *(undefined4 *)puVar2 = uVar18;
  puVar4 = PTR_DAT_0c02f180;
  puVar3 = PTR_DAT_0c02f17c;
  puVar2 = PTR_DAT_0c02f160;
  puVar1 = PTR_DAT_0c02f15c;
  *puRam0c02f158 = 0;
  *puVar3 = 0;
  *puVar1 = 0;
  *(undefined4 *)puVar4 = 0;
  *(undefined4 *)puVar2 = 0;
  func_0x0c02ead6();
  func_0x0c02eac6();
  puVar6 = PTR_LAB_0c02f194;
  puVar5 = PTR_DAT_0c02f190;
  puVar4 = PTR_DAT_0c02f18c;
  puVar3 = PTR_DAT_0c02f188;
  puVar2 = PTR_DAT_0c02f184;
  puVar1 = PTR_DAT_0c02f164;
  puVar17 = PTR_DAT_0c02f164 + 4;
  do {
    (*(code *)puVar6)(1);
    puVar12 = PTR_DAT_0c02f420;
    puVar11 = PTR_DAT_0c02f41c;
    puVar10 = PTR_DAT_0c02f414;
    puVar9 = PTR_DAT_0c02f408;
    puVar15 = PTR_DAT_0c02f404;
    iVar13 = *(int *)PTR_DAT_0c02f16c;
    if (iVar13 == 0) {
      iVar13 = (*(code *)PTR_LAB_0c02f148)(puVar2,puVar3,4);
      if (iVar13 == 0) {
        *PTR_DAT_0c02f14c = 0;
        func_0x0c02ead6();
        func_0x0c02eac6();
        (*(code *)PTR_FUN_0c02f198)(puVar1,puVar4,0x40);
        uVar18 = 0x40;
      }
      else {
        if (*puVar2 != 'A') {
          if (*puVar2 == '@') {
            *PTR_DAT_0c02f400 = 0xd;
            func_0x0c02ead6();
            func_0x0c02eac6();
            cVar14 = func_0x0c02eb56(puVar1);
            if (cVar14 == '\0') {
              cVar14 = func_0x0c02eb70(puVar17);
              if (cVar14 != '\0') {
                puVar1[7] = 0xff;
                puVar1[6] = 0xff;
                puVar1[5] = 0xff;
                puVar1[4] = 0xff;
              }
              uVar18 = 8;
              goto LAB_0c02f546;
            }
          }
          goto LAB_0c02f554;
        }
        *PTR_DAT_0c02f14c = 0xd;
        func_0x0c02ead6();
        func_0x0c02eac6();
        uVar18 = 1;
        *puVar1 = 0x50;
      }
      puVar7 = puRam0c02f19c;
      *(undefined4 *)PTR_DAT_0c02f160 = uVar18;
      puVar8 = puRam0c02f1a0;
      uVar18 = *puVar7;
      *puRam0c02f158 = 1;
      puVar15 = PTR_DAT_0c02f16c;
      *puVar8 = uVar18;
      *(undefined4 *)puVar15 = 0x23;
      goto LAB_0c02f554;
    }
    if (iVar13 == 0x23) {
      if (*PTR_DAT_0c02f400 == '\0') {
        if (*puVar2 == -0xf) {
          *(int *)PTR_DAT_0c02f404 = *(int *)PTR_DAT_0c02f404 + 1;
          iVar13 = *(int *)puVar9;
          *(undefined4 *)PTR_DAT_0c02f40c = 0;
          if (iVar13 + 0x3cU < 0x100000) {
            func_0x0c02eaae(*(undefined4 *)PTR_DAT_0c02f410,4,0x3c);
            puVar15 = PTR_DAT_0c02f410;
            iVar13 = *(int *)PTR_DAT_0c02f410;
            *(int *)PTR_DAT_0c02f408 = *(int *)PTR_DAT_0c02f408 + 0x3c;
            *(int *)puVar15 = iVar13 + 0x3c;
            (*(code *)PTR_FUN_0c02f418)(puVar1,puVar5,0x40);
            puVar1[2] = puVar2[2];
            puVar1[3] = puVar2[3];
            func_0x0c02eac6();
            *(undefined4 *)PTR_DAT_0c02f41c = 0x40;
            *PTR_DAT_0c02f420 = 1;
          }
          else {
            func_0x0c02eaae(*(undefined4 *)PTR_DAT_0c02f410,4,0x100000 - iVar13);
            puVar15 = PTR_DAT_0c02f410;
            uVar18 = *(undefined4 *)PTR_DAT_0c02f410;
            *(undefined4 *)PTR_DAT_0c02f408 = 0x100000;
            *(undefined4 *)puVar15 = uVar18;
            *(undefined4 *)PTR_DAT_0c02f414 = 0x25;
          }
        }
        else {
          *(int *)PTR_DAT_0c02f40c = *(int *)PTR_DAT_0c02f40c + 1;
        }
        puVar15 = PTR_DAT_0c02f424;
        if (25000 < *(uint *)PTR_DAT_0c02f40c) {
          *(undefined4 *)PTR_DAT_0c02f414 = 0xe0;
          *(undefined4 *)puVar15 = 0xe5;
          puVar15 = PTR_DAT_0c02f428;
LAB_0c02f4e4:
          (*(code *)PTR_FUN_0c02f590)(puVar1,puVar15,0x40);
          uVar18 = 0x40;
          goto LAB_0c02f546;
        }
      }
      else {
        iVar13 = *(int *)PTR_DAT_0c02f404;
        if (iVar13 == *piRam0c02f42c) {
          *(int *)PTR_DAT_0c02f40c = *(int *)PTR_DAT_0c02f40c + 1;
        }
        else {
          *(undefined4 *)PTR_DAT_0c02f40c = 0;
          iVar19 = *(int *)PTR_DAT_0c02f408;
          *(int *)puVar15 = iVar13 + 1;
          if (0xfffff < iVar19 + 0x200U) {
            *(undefined4 *)PTR_DAT_0c02f414 = 0x24;
          }
          func_0x0c02eaae(*(undefined4 *)PTR_DAT_0c02f410,0,0x200);
          func_0x0c02eac6();
          puVar9 = PTR_DAT_0c02f410;
          puVar15 = PTR_DAT_0c02f408;
          iVar19 = *(int *)PTR_DAT_0c02f410;
          iVar13 = *(int *)PTR_DAT_0c02f408;
          *puVar1 = 0x52;
          *(int *)puVar9 = iVar19 + 0x200;
          *(int *)puVar15 = iVar13 + 0x200;
          puVar15 = PTR_DAT_0c02f420;
          *(undefined4 *)PTR_DAT_0c02f41c = 1;
          *puVar15 = 1;
        }
        puVar15 = PTR_DAT_0c02f424;
        if (25000 < *(uint *)PTR_DAT_0c02f40c) {
          *(undefined4 *)PTR_DAT_0c02f414 = 0xe0;
          *(undefined4 *)puVar15 = 0xe5;
          *puVar1 = 0xe5;
          goto LAB_0c02f544;
        }
      }
    }
    else {
      if (iVar13 == 0x24) {
        if (*puVar2 == '\x04') {
          func_0x0c02eac6();
          puVar9 = PTR_DAT_0c02f420;
          puVar15 = PTR_DAT_0c02f41c;
          *(undefined4 *)PTR_DAT_0c02f414 = 0x25;
          *(undefined4 *)puVar15 = 1;
          *puVar9 = 1;
          *puVar1 = 0x53;
        }
        else {
          *puRam0c02f430 = *puRam0c02f430 + 1;
        }
        puVar15 = PTR_DAT_0c02f424;
        if (25000 < *puRam0c02f430) {
          *(undefined4 *)PTR_DAT_0c02f414 = 0xe0;
          *(undefined4 *)puVar15 = 0xe6;
          *puVar1 = 0xe6;
          goto LAB_0c02f544;
        }
        goto LAB_0c02f554;
      }
      if (iVar13 == 0x25) {
        cVar14 = *PTR_DAT_0c02f400;
        if (*(int *)PTR_DAT_0c02f408 == 0x100000) {
          if (cVar14 == '\r') {
            *puVar1 = 0x54;
            *(undefined4 *)puVar11 = 1;
            uVar18 = uRam0c02f434;
            *puVar12 = 1;
            cVar14 = func_0x0c02eae6(uVar18);
            puVar9 = PTR_DAT_0c02f420;
            puVar15 = PTR_DAT_0c02f41c;
            if (cVar14 == '\x01') {
              *(undefined4 *)PTR_DAT_0c02f424 = 0xe7;
LAB_0c02f3e8:
              *puVar1 = 0xe0;
            }
            else {
              *puVar1 = 0x55;
              *(undefined4 *)puVar15 = 1;
              uVar18 = uRam0c02f434;
              *puVar9 = 1;
              iVar13 = func_0x0c02eb9c(uVar18);
              *piRam0c02f438 = iVar13;
              if (iVar13 == 0xff) {
                *(undefined4 *)PTR_DAT_0c02f424 = 0xe3;
                goto LAB_0c02f3e8;
              }
              *puVar1 = 0x56;
            }
            uVar18 = 1;
            goto LAB_0c02f3f4;
          }
          iVar13 = func_0x0c02eb9c(uRam0c02f56c);
          *(int *)PTR_DAT_0c02f570 = iVar13;
          if (iVar13 == 0xff) {
            *(undefined4 *)PTR_DAT_0c02f574 = 0xe3;
          }
        }
        else {
          *(undefined4 *)PTR_DAT_0c02f424 = 0xe4;
          *(undefined4 *)puVar10 = 0xe0;
          if (cVar14 != '\0') goto LAB_0c02f3e8;
          (*(code *)PTR_FUN_0c02f418)(puVar1,PTR_DAT_0c02f428,0x40);
          uVar18 = 0x40;
LAB_0c02f3f4:
          puVar15 = PTR_DAT_0c02f41c;
          *PTR_DAT_0c02f420 = 1;
          *(undefined4 *)puVar15 = uVar18;
        }
        if (*(int *)PTR_DAT_0c02f574 == 0) {
          cVar14 = *PTR_DAT_0c02f57c;
          *(undefined4 *)PTR_DAT_0c02f578 = 0x80;
          if (cVar14 != '\r') goto LAB_0c02f554;
          *puVar1 = 0x57;
        }
        else {
          *(undefined4 *)PTR_DAT_0c02f578 = 0xe0;
          *puVar1 = 0xe0;
        }
      }
      else {
        if (iVar13 != 0x80) goto LAB_0c02f554;
        (*(code *)PTR_LAB_0c02f580)();
        iVar13 = *(int *)PTR_DAT_0c02f570;
        if (iVar13 == 0xf1) {
LAB_0c02f4aa:
          iVar13 = (*(code *)PTR_FUN_0c02f588)();
        }
        else if (iVar13 == 0xf2) {
          iVar13 = (*(code *)PTR_FUN_0c02f584)();
        }
        else {
          if (iVar13 == 0xf5) goto LAB_0c02f4aa;
          iVar13 = -1;
        }
        puVar9 = PTR_DAT_0c02f598;
        puVar15 = PTR_DAT_0c02f574;
        cVar14 = *PTR_DAT_0c02f57c;
        if (iVar13 == 0) {
          *(undefined4 *)PTR_DAT_0c02f578 = 0x81;
          *(undefined4 *)puVar15 = 0;
          if (cVar14 == '\0') {
            puVar15 = PTR_DAT_0c02f58c;
            goto LAB_0c02f4e4;
          }
          *puVar1 = 0x81;
        }
        else {
          if (iVar13 == -3) {
            uVar16 = 0xe8;
            *(undefined4 *)PTR_DAT_0c02f578 = 0xe0;
            *(undefined4 *)PTR_DAT_0c02f574 = 0xe8;
          }
          else {
            if (iVar13 == -2) {
              *(undefined4 *)PTR_DAT_0c02f578 = 0xe0;
              *(undefined4 *)PTR_DAT_0c02f574 = 0xe9;
              if (cVar14 != '\r') goto LAB_0c02f554;
              *puVar1 = 0xe9;
              goto LAB_0c02f544;
            }
            if (iVar13 == -4) {
              *(undefined4 *)PTR_DAT_0c02f594 = 1;
              *puVar9 = 1;
              *puVar1 = 0xea;
            }
            uVar16 = 0xeb;
            *(undefined4 *)PTR_DAT_0c02f578 = 0xe0;
            *(undefined4 *)PTR_DAT_0c02f574 = 0xeb;
          }
          if (cVar14 != '\r') goto LAB_0c02f554;
          *puVar1 = uVar16;
        }
      }
LAB_0c02f544:
      uVar18 = 1;
LAB_0c02f546:
      puVar15 = PTR_DAT_0c02f594;
      *PTR_DAT_0c02f598 = 1;
      *(undefined4 *)puVar15 = uVar18;
    }
LAB_0c02f554:
    if (*(int *)PTR_DAT_0c02f578 == 0) {
      *(undefined4 *)PTR_DAT_0c02f574 = 0;
    }
  } while( true );
}


// ===== FUN_0c02eb9c @ 0c02eb9c (query 0x0C02EB9C)

undefined4 FUN_0c02eb9c(void)

{
  undefined *puVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  int aiStack_c4 [4];
  char acStack_b4 [28];
  char acStack_98 [24];
  char acStack_80 [13];
  char acStack_73 [7];
  char acStack_6c [4];
  char cStack_68;
  char cStack_67;
  char cStack_66;
  char cStack_65;
  char cStack_64;
  char cStack_63;
  char cStack_62;
  char cStack_61;
  char cStack_60;
  char cStack_5f;
  char acStack_5c [4];
  undefined1 uStack_58;
  undefined1 uStack_57;
  undefined1 uStack_56;
  undefined1 uStack_55;
  undefined1 uStack_54;
  undefined1 uStack_53;
  undefined1 uStack_52;
  undefined1 uStack_51;
  undefined1 uStack_50;
  undefined1 uStack_4f;
  undefined1 uStack_4e;
  undefined1 uStack_4d;
  undefined1 uStack_4c;
  undefined1 uStack_4b;
  undefined1 uStack_4a;
  undefined1 uStack_49;
  undefined1 uStack_48;
  undefined1 uStack_47;
  undefined1 uStack_46;
  undefined1 uStack_45;
  undefined1 uStack_44;
  undefined1 uStack_43;
  undefined1 uStack_42;
  undefined1 uStack_41;
  undefined1 uStack_40;
  undefined1 uStack_3f;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int *piStack_24;
  
  puVar1 = PTR_LAB_0c02ed1c;
  piVar10 = piRam0c02ed14;
  piVar9 = aiStack_c4;
  aiStack_c4[0] = *piRam0c02ed14;
  (*(code *)PTR_LAB_0c02ed1c)();
  (*(code *)puVar1)();
  pcVar5 = PTR_s_DJMMIDversion_0c02ed24;
  (*(code *)puVar1)();
  piVar2 = piRam0c02ed30;
  acStack_6c[0] = *pcVar5;
  acStack_6c[1] = pcVar5[1];
  iVar11 = 0;
  acStack_6c[2] = pcVar5[2];
  acStack_6c[3] = pcVar5[3];
  acStack_5c[0] = *PTR_s_DJMMIDFootPrint_0c02ed2c;
  cStack_68 = pcVar5[4];
  iVar13 = 0xf0;
  cStack_67 = pcVar5[5];
  cStack_66 = pcVar5[6];
  cStack_65 = pcVar5[7];
  cStack_64 = pcVar5[8];
  aiStack_c4[1] = piVar10[1];
  cStack_63 = pcVar5[9];
  aiStack_c4[2] = piVar10[2];
  iVar7 = 4;
  cStack_62 = pcVar5[10];
  aiStack_c4[3] = piVar10[3];
  cStack_61 = pcVar5[0xb];
  iStack_3c = 0xf0;
  cStack_60 = pcVar5[0xc];
  iStack_38 = 0xf0;
  cStack_5f = pcVar5[0xd];
  iStack_34 = 0xf0;
  acStack_5c[1] = PTR_s_DJMMIDFootPrint_0c02ed2c[1];
  iStack_30 = 0xf0;
  acStack_5c[2] = PTR_s_DJMMIDFootPrint_0c02ed2c[2];
  iStack_2c = 0xf0;
  acStack_5c[3] = PTR_s_DJMMIDFootPrint_0c02ed2c[3];
  iStack_28 = 0xf0;
  uStack_58 = PTR_s_DJMMIDFootPrint_0c02ed2c[4];
  uStack_57 = PTR_s_DJMMIDFootPrint_0c02ed2c[5];
  uStack_56 = PTR_s_DJMMIDFootPrint_0c02ed2c[6];
  uStack_55 = PTR_s_DJMMIDFootPrint_0c02ed2c[7];
  uStack_54 = PTR_s_DJMMIDFootPrint_0c02ed2c[8];
  uStack_53 = PTR_s_DJMMIDFootPrint_0c02ed2c[9];
  uStack_52 = PTR_s_DJMMIDFootPrint_0c02ed2c[10];
  uStack_51 = PTR_s_DJMMIDFootPrint_0c02ed2c[0xb];
  uStack_50 = PTR_s_DJMMIDFootPrint_0c02ed2c[0xc];
  uStack_4f = PTR_s_DJMMIDFootPrint_0c02ed2c[0xd];
  uStack_4e = PTR_s_DJMMIDFootPrint_0c02ed2c[0xe];
  uStack_4d = PTR_s_DJMMIDFootPrint_0c02ed2c[0xf];
  piVar10 = piRam0c02ed30;
  do {
    if ((iVar11 != 2) && (*piVar10 != *piVar9)) {
      iStack_3c = 0xff;
      break;
    }
    iVar7 = iVar7 + -1;
    iVar11 = iVar11 + 1;
    piVar10 = piVar10 + 1;
    piVar9 = piVar9 + 1;
  } while (iVar7 != 0);
  uVar3 = (*pcRam0c02ed34)(acStack_b4);
  piVar10 = piVar2 + 0x1600;
  pcVar5 = acStack_b4;
  for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 1) {
    if (*(char *)piVar10 != *pcVar5) {
      iStack_38 = 0xff;
      break;
    }
    piVar10 = (int *)((int)piVar10 + 1);
    pcVar5 = pcVar5 + 1;
  }
  iVar7 = 1;
  piVar10 = piVar2 + 0xffff;
  do {
    if (*piVar10 == iRam0c02ed38) {
      iStack_34 = 0xf1;
      break;
    }
    iVar7 = iVar7 + -1;
    piVar10 = piVar10 + 1;
  } while (iVar7 != 0);
  uVar3 = (*pcRam0c02eed4)(acStack_98);
  piVar10 = piVar2 + 0x10200;
  pcVar5 = acStack_98;
  for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 1) {
    if (*(char *)piVar10 != *pcVar5) {
      iStack_30 = 0xff;
      break;
    }
    piVar10 = (int *)((int)piVar10 + 1);
    pcVar5 = pcVar5 + 1;
  }
  pcVar5 = acStack_80;
  piVar10 = piVar2 + 0x3bc00;
  iVar11 = 0;
  iVar7 = 0xd;
  do {
    if (*(char *)piVar10 != *pcVar5) {
      iVar14 = 0xff;
      break;
    }
    iVar7 = iVar7 + -1;
    iVar11 = iVar11 + 1;
    piVar10 = (int *)((int)piVar10 + 1);
    pcVar5 = pcVar5 + 1;
    iVar14 = iVar13;
  } while (iVar7 != 0);
  iVar7 = 0;
  if (iVar11 == 0xd) {
    pcVar8 = acStack_73;
    uVar3 = 0xd;
    for (pcVar5 = (char *)((int)piVar2 + 0xef00d);
        (uVar3 < 100 && (iVar11 = (int)*pcVar5, iVar11 != 0)); pcVar5 = pcVar5 + 1) {
      if ((0x2f < iVar11) && (iVar11 < 0x3a)) {
        iVar7 = iVar7 * 10 + iVar11 + -0x30;
      }
      if (iVar11 != *pcVar8) {
        iVar14 = 0xf1;
      }
      uVar3 = uVar3 + 1;
      pcVar8 = pcVar8 + 1;
    }
    if (iVar14 != 0xf1) {
      iVar14 = 0xf5;
    }
  }
  iVar11 = 1;
  piVar10 = piVar2 + 0x3bfff;
  do {
    if (*piVar10 != iRam0c02eed8) {
      iStack_2c = 0xff;
      break;
    }
    iVar11 = iVar11 + -1;
    piVar10 = piVar10 + 1;
  } while (iVar11 != 0);
  pcVar5 = acStack_6c;
  piVar10 = piVar2 + 0x3f000;
  iVar12 = 0;
  iVar11 = 0xd;
  do {
    if (*(char *)piVar10 != *pcVar5) {
      iVar13 = 0xff;
      break;
    }
    iVar11 = iVar11 + -1;
    iVar12 = iVar12 + 1;
    piVar10 = (int *)((int)piVar10 + 1);
    pcVar5 = pcVar5 + 1;
  } while (iVar11 != 0);
  uVar3 = 0;
  if (iVar12 == 0xd) {
    uVar4 = 0xd;
    for (pcVar5 = (char *)((int)piVar2 + 0xfc00d);
        (uVar4 < 100 && (iVar11 = (int)*pcVar5, iVar11 != 0)); pcVar5 = pcVar5 + 1) {
      if ((0x2f < iVar11) && (iVar11 < 0x3a)) {
        uVar3 = uVar3 * 10 + iVar11 + -0x30;
      }
      uVar4 = uVar4 + 1;
    }
  }
  uVar4 = (*pcRam0c02eed4)(acStack_5c);
  uVar6 = 0;
  pcVar5 = acStack_5c;
  piVar10 = piVar2 + 0x3fffc;
  do {
    if (uVar4 <= uVar6) {
LAB_0c02eeae:
      if (iStack_3c != 0xff) {
        if ((iVar13 == 0xff) || (iStack_28 == 0xff)) {
          if ((iStack_38 != 0xff) &&
             ((((iVar14 != 0xff && (iStack_2c != 0xff)) && (iStack_30 != 0xff)) && (iVar7 != 0)))) {
            uVar15 = 0xf2;
            if ((iStack_34 == 0xf1) && (uVar15 = 0xf5, iVar14 != 0xf5)) {
              uVar15 = 0xf1;
            }
            uStack_4c = *PTR_s_FULLROM_0c02f140;
            uStack_4b = PTR_s_FULLROM_0c02f140[1];
            uStack_4a = PTR_s_FULLROM_0c02f140[2];
            uStack_49 = PTR_s_FULLROM_0c02f140[3];
            uStack_48 = PTR_s_FULLROM_0c02f140[4];
            piStack_24 = piVar2 + 0x3fffc;
            uStack_47 = PTR_s_FULLROM_0c02f140[5];
            uStack_46 = PTR_s_FULLROM_0c02f140[6];
            uStack_45 = PTR_s_FULLROM_0c02f140[7];
            uStack_44 = *PTR_s_PROGRAM_0c02f144;
            uStack_43 = PTR_s_PROGRAM_0c02f144[1];
            uStack_42 = PTR_s_PROGRAM_0c02f144[2];
            uStack_41 = PTR_s_PROGRAM_0c02f144[3];
            uStack_40 = PTR_s_PROGRAM_0c02f144[4];
            uStack_3f = PTR_s_PROGRAM_0c02f144[5];
            uStack_3e = PTR_s_PROGRAM_0c02f144[6];
            uStack_3d = PTR_s_PROGRAM_0c02f144[7];
            iVar7 = (*(code *)PTR_LAB_0c02f148)(piStack_24,&uStack_4c,7);
            if (iVar7 == 0) {
              return 0xf2;
            }
            iVar7 = (*(code *)PTR_LAB_0c02f148)(piStack_24,&uStack_44,7);
            if (iVar7 == 0) {
              return 0xf1;
            }
            return uVar15;
          }
        }
        else if ((uVar3 != 0) && (uVar3 < 10)) {
          return 0xf2;
        }
      }
      return 0xff;
    }
    if (*(char *)piVar10 != *pcVar5) {
      iStack_28 = 0xff;
      goto LAB_0c02eeae;
    }
    uVar6 = uVar6 + 1;
    piVar10 = (int *)((int)piVar10 + 1);
    pcVar5 = pcVar5 + 1;
  } while( true );
}


// ===== FUN_0c02eae6 @ 0c02eae6 (query 0x0C02EAE6)

bool FUN_0c02eae6(byte *param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  uint uVar4;
  
  uVar2 = 0;
  pbVar3 = param_1;
  for (uVar4 = 0; uVar4 < param_2 - 4U; uVar4 = uVar4 + 1) {
    bVar1 = *pbVar3;
    pbVar3 = pbVar3 + 1;
    uVar2 = uVar2 + bVar1;
  }
  return (uint)param_1[param_2 + -4] != (uVar2 & 0xff) ||
         ((uint)param_1[param_2 + -3] != (uVar2 >> 8 & 0xff) ||
         ((uint)param_1[param_2 + -2] != (uVar2 >> 0x10 & 0xff) ||
         (uint)param_1[param_2 + -1] != uVar2 >> 0x18));
}


// ===== FUN_0c02efae @ 0c02efae (query 0x0C02EFAE)

void FUN_0c02efae(void)

{
  undefined *puVar1;
  short sVar2;
  undefined4 uVar3;
  
  if (*PTR_DAT_0c02f14c == '\0') {
    if ((((*(ushort *)(iRam0c02f150 + 0xe) & 0x7000) == 0x5000) &&
        (sVar2 = (*pcRam0c02f154)(7), puVar1 = PTR_DAT_0c02f15c, sVar2 == 1)) &&
       (*pcRam0c02f158 == '\x01')) {
      if (*PTR_DAT_0c02f15c == '\0') {
        *pcRam0c02f158 = '\0';
        uVar3 = *(undefined4 *)PTR_DAT_0c02f160;
        *puVar1 = 1;
                    /* WARNING: Could not recover jumptable at 0x0c02eff8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)PTR_LAB_0c02f168)(7,uVar3,PTR_DAT_0c02f164);
        return;
      }
    }
  }
  else if ((((*(ushort *)(iRam0c02f150 + 10) & 0x7000) == 0x5000) &&
           (sVar2 = (*pcRam0c02f154)(5), puVar1 = PTR_DAT_0c02f15c, sVar2 == 1)) &&
          (*pcRam0c02f158 == '\x01')) {
    if (*PTR_DAT_0c02f15c == '\0') {
      *pcRam0c02f158 = '\0';
      uVar3 = *(undefined4 *)PTR_DAT_0c02f160;
      *puVar1 = 1;
                    /* WARNING: Could not recover jumptable at 0x0c02f03a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_LAB_0c02f168)(5,uVar3,PTR_DAT_0c02f164);
      return;
    }
  }
  return;
}


// ===== FUN_0c021f10 @ 0c021f10 (query 0x0C021F10)

void FUN_0c021f10(void)

{
  FUN_0c021f1c(0);
  return;
}


