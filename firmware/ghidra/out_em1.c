// ===== FUN_0c022364 @ 0c022364 (query 0x0C022364)

void FUN_0c022364(void)

{
  undefined2 *puVar1;
  undefined *puVar2;
  
  puVar1 = DAT_0c022468;
  *DAT_0c022468 = 0xaa;
  puVar2 = PTR_PTR_0c02246c;
  *(undefined2 *)PTR_PTR_0c02246c = 0x55;
  *puVar1 = 0x80;
  *puVar1 = 0xaa;
  *(undefined2 *)puVar2 = 0x55;
  *puVar1 = 0x10;
  return;
}


// ===== FUN_0c022386 @ 0c022386 (query 0x0C022386)

void FUN_0c022386(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined *puVar2;
  
  puVar1 = DAT_0c022468;
  *DAT_0c022468 = 0xaa;
  puVar2 = PTR_PTR_0c02246c;
  *(undefined2 *)PTR_PTR_0c02246c = 0x55;
  *puVar1 = 0x80;
  *puVar1 = 0xaa;
  *(undefined2 *)puVar2 = 0x55;
  *param_1 = 0x30;
  return;
}


// ===== FUN_0c022426 @ 0c022426 (query 0x0C022428)

void FUN_0c022426(undefined2 *param_1,undefined2 param_2)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_0c022468;
  *DAT_0c022468 = 0xaa;
  *(undefined2 *)PTR_PTR_0c02246c = 0x55;
  *puVar1 = 0xa0;
  *param_1 = param_2;
  return;
}


// ===== FUN_0c023714 @ 0c023714 (query 0x0C023714)

/* WARNING: Removing unreachable block (ram,0x0c02380e) */
/* WARNING: Removing unreachable block (ram,0x0c023780) */

void FUN_0c023714(void)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  int iVar9;
  undefined **ppuVar10;
  char *pcVar11;
  int *piVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  undefined4 uVar17;
  uint uVar18;
  undefined4 uVar19;
  int iVar20;
  int *piVar21;
  int *piVar22;
  undefined4 uVar23;
  undefined1 uStack00000000;
  undefined *puStack00000004;
  int iStack00000008;
  
  puVar2 = PTR_DAT_0c02392c;
  _uStack00000000 = PTR_PTR_0c023920;
  puStack00000004 = PTR_PTR_0c023924;
  pcVar11 = PTR_s_DJMMIDversion_3_00_0c023928;
  for (iStack00000008 = 0; iStack00000008 < 100; iStack00000008 = iStack00000008 + 1) {
    if (*pcVar11 == '=') {
      pcVar11 = pcVar11 + 1;
      break;
    }
    pcVar11 = pcVar11 + 1;
  }
  cVar1 = *pcVar11;
  *(int *)PTR_DAT_0c02392c = cVar1 + -0x30;
  iVar20 = 2;
  iVar9 = pcVar11[2] + -0x30 + (cVar1 + -0x30) * 10;
  *(int *)puVar2 = iVar9;
  *(int *)puVar2 = pcVar11[3] + -0x30 + iVar9 * 10;
  (*(code *)PTR_FUN_0c023930)();
  uVar16 = 0;
  piVar12 = (int *)register0x0000003c;
  piVar21 = &iStack00000008;
  piVar22 = &iStack00000008;
  do {
    *piVar21 = 0x3f;
    iVar9 = *piVar12;
    while ((iVar13 = *piVar22, -1 < iVar13 && (*(int *)(iVar13 * 0x80 + iVar9) == -1))) {
      *piVar22 = iVar13 + -1;
    }
    if (-1 < *piVar21) break;
    iVar20 = iVar20 + -1;
    uVar16 = uVar16 + 1;
    piVar12 = piVar12 + 1;
    piVar21 = piVar21 + 1;
    piVar22 = piVar22 + 1;
  } while (iVar20 != 0);
  if (uVar16 < 2) {
    (*(code *)PTR_FUN_0c023944)
              (PTR_DAT_0c023934,
               (&iStack00000008)[uVar16] * 0x80 + *(int *)(&uStack00000000 + uVar16 * 4),0x80);
    puVar7 = PTR_DAT_0c023934;
    ppuVar10 = *(undefined ***)(PTR_DAT_0c023934 + 4);
    *(undefined ***)PTR_DAT_0c023910 = ppuVar10;
    puVar4 = PTR_DAT_0c02393c;
    puVar2 = PTR_DAT_0c0238fc;
    uVar16 = *(uint *)(puVar7 + 0x10);
    uVar17 = *(undefined4 *)(puVar7 + 0x14);
    uVar14 = *(uint *)(puVar7 + 8);
    uVar19 = *(undefined4 *)(puVar7 + 0x1c);
    *(uint *)PTR_DAT_0c0238f8 = uVar16;
    *(undefined4 *)puVar2 = uVar17;
    puVar3 = PTR_DAT_0c023900;
    uVar18 = *(uint *)(puVar7 + 0x18);
    uVar23 = *(undefined4 *)(puVar7 + 0x20);
    *(uint *)puVar4 = uVar14;
    puVar5 = PTR_DAT_0c02390c;
    *(undefined4 *)puVar3 = uVar19;
    puVar4 = PTR_DAT_0c023904;
    uVar17 = *(undefined4 *)(puVar7 + 0x24);
    *(uint *)puVar5 = uVar18;
    *(undefined4 *)puVar4 = uVar23;
    puVar5 = PTR_DAT_0c023908;
    uVar19 = *(undefined4 *)(puVar7 + 0x28);
    *(undefined4 *)PTR_DAT_0c023908 = uVar17;
    *(undefined4 *)PTR_DAT_0c023914 = uVar19;
    uVar15 = *(uint *)(puVar7 + 0xc);
    *(undefined4 *)PTR_DAT_0c023918 = *(undefined4 *)(puVar7 + 0x2c);
    puVar8 = PTR_DAT_0c023940;
    puVar6 = PTR_DAT_0c02391c;
    uVar17 = *(undefined4 *)(puVar7 + 0x30);
    *(uint *)PTR_DAT_0c023940 = uVar15;
    *(undefined4 *)puVar6 = uVar17;
    if (&PTR_00003840 < ppuVar10) {
      *(undefined ***)PTR_DAT_0c023910 = &PTR_00003840;
    }
    if (0x3ff < uVar14) {
      uVar14 = 0;
      *(undefined4 *)PTR_DAT_0c02393c = 0;
      *(undefined4 *)puVar2 = 0;
    }
    if ((0x3ff < uVar15) || (uVar15 < 0x200)) {
      uVar15 = 0x3ff;
      *(undefined4 *)puVar2 = 0;
      *(undefined4 *)puVar8 = 0x3ff;
    }
    if (uVar14 == uVar15) {
      *(undefined4 *)puVar8 = 0x3ff;
      *(undefined4 *)PTR_DAT_0c02393c = 0;
      *(undefined4 *)puVar2 = 0;
    }
    if (1 < uVar16) {
      *(undefined4 *)PTR_DAT_0c0238f8 = 1;
    }
    if (0x21 < uVar18) {
      *(undefined4 *)PTR_DAT_0c02390c = 0x10;
    }
    if (0x21 < *(uint *)puVar3) {
      *(undefined4 *)puVar3 = 0x10;
    }
    if (0x21 < *(uint *)puVar4) {
      *(undefined4 *)puVar4 = 0x20;
    }
    if (0x21 < *(uint *)puVar5) {
      *(undefined4 *)puVar5 = 0x20;
    }
    if (0x34 < *(uint *)PTR_DAT_0c023914) {
      *(undefined4 *)PTR_DAT_0c023914 = 6;
    }
    if (2 < *(uint *)PTR_DAT_0c023918) {
      *(undefined4 *)PTR_DAT_0c023918 = 0;
    }
  }
  else {
    (*(code *)PTR_FUN_0c023938)(PTR_DAT_0c023934,0xffffffff,0x80);
    puVar2 = PTR_DAT_0c023940;
    puVar3 = PTR_DAT_0c023910;
    *(undefined4 *)PTR_DAT_0c02393c = 0;
    *(undefined4 *)puVar2 = 0x3ff;
    puVar4 = PTR_DAT_0c023904;
    puVar2 = PTR_DAT_0c0238f8;
    *(undefined ***)puVar3 = &PTR_00003840;
    *(undefined4 *)puVar2 = 1;
    puVar5 = PTR_DAT_0c02390c;
    puVar3 = PTR_DAT_0c023900;
    puVar2 = PTR_DAT_0c0238fc;
    *(undefined4 *)puVar4 = 0x20;
    puVar6 = PTR_DAT_0c023914;
    puVar4 = PTR_DAT_0c023908;
    *(undefined4 *)puVar2 = 0;
    puVar2 = PTR_DAT_0c023918;
    *(undefined4 *)puVar5 = 0x10;
    *(undefined4 *)puVar3 = 0x10;
    *(undefined4 *)puVar4 = 0x20;
    *(undefined4 *)puVar6 = 6;
    *(undefined4 *)puVar2 = 0;
  }
  return;
}


// ===== FUN_0c02eb5a @ 0c02eb5a (query 0x0C02EB5A)

undefined4 FUN_0c02eb5a(int param_1)

{
  uint *puVar1;
  undefined1 uVar2;
  undefined1 *in_r1;
  int iVar3;
  uint uVar4;
  
  puVar1 = puRam0c02ed0c;
  iVar3 = 0x18;
  do {
    uVar4 = -iVar3;
    param_1 = param_1 + -1;
    iVar3 = iVar3 + -8;
    if ((int)uVar4 < 1) {
      if ((int)uVar4 < -0x1f) {
        uVar2 = 0;
      }
      else {
        uVar2 = (undefined1)(*puVar1 >> (~uVar4 & 0x1f) + 1);
      }
    }
    else {
      uVar2 = (undefined1)(*puVar1 << (uVar4 & 0x1f));
    }
    *in_r1 = uVar2;
    in_r1 = in_r1 + 1;
  } while (param_1 != 0);
  return 0;
}


// ===== FUN_0c02eb72 @ 0c02eb72 (query 0x0C02EB72)

undefined4 FUN_0c02eb72(char *param_1)

{
  char cVar1;
  undefined4 in_r1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = pcRam0c02ed10;
  do {
    cVar1 = *pcVar3;
    cVar2 = '\0';
    if (cVar1 == '\0') goto LAB_0c02eb86;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '=');
  cVar2 = *pcVar3;
LAB_0c02eb86:
  if (cVar2 == '\0') {
    return 1;
  }
  while (cVar2 != '\0') {
    cVar2 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    *param_1 = cVar2;
    param_1 = param_1 + 1;
    cVar2 = *pcVar3;
  }
  return in_r1;
}


// ===== emerg_entry @ 0c022f32 (query 0x0C022F32)

/* WARNING: Removing unreachable block (ram,0x0c022f3c) */
/* WARNING: Removing unreachable block (ram,0x0c022f44) */
/* WARNING: Removing unreachable block (ram,0x0c022fa2) */

void emerg_entry(void)

{
  (*(code *)PTR_FUN_0c023014)();
  (*(code *)PTR_FUN_0c023018)();
  (*(code *)PTR_FUN_0c022ff0)(6,PTR_DAT_0c02301c);
  (*(code *)PTR_FUN_0c022ff0)(8,PTR_DAT_0c023020);
  (*(code *)PTR_FUN_0c023024)();
  (*(code *)PTR_FUN_0c022ff4)(6,0);
  (*(code *)PTR_FUN_0c023028)();
  (*(code *)PTR_FUN_0c02302c)();
  do {
  } while( true );
}


