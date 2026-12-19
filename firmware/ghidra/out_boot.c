// ===== FUN_00000a24 @ 00000a24 (query 0x00000a24)

void FUN_00000a24(void)

{
  undefined4 uVar1;
  ushort uVar2;
  undefined4 uVar3;
  int unaff_r13;
  undefined2 *unaff_r14;
  undefined2 uStack00000000;
  
  (*(code *)PTR_boot_hwinit_00000ca4)();
  uStack00000000 = *unaff_r14;
  *(undefined2 *)(unaff_r13 + 0x127f8) = 0;
  uVar3 = boot_select_mode();
  (*(code *)PTR_boot_loader_00000ca8)(uVar3);
  CCR1 = 0x908;
  uVar1 = CCR1;
  uVar2 = IBNR;
  IBNR = uVar2 & 0x3fff | 0x4000;
  (*(code *)PTR_main_stub_00000cb0)(uVar3,&ICR0,&CCR1,PTR_PTR_00000cac + -0x10);
  return;
}


// ===== boot_select_mode @ 00000b44 (query 0x00000b44)

undefined4 boot_select_mode(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 local_c;
  
  puVar1 = PTR_s_DJMMIDversion_3_00_00000cb4;
  local_c = 0;
  iVar2 = FUN_00000dd4();
  if ((iVar2 == 0) || (iVar2 = FUN_00000d9c(), iVar2 == 0)) {
    iVar2 = FUN_00000cf4();
    if ((iVar2 == 0) || (iVar2 = FUN_00000d2c(), iVar2 == 0)) {
      iVar2 = FUN_00000c34();
      if ((iVar2 == 0) || (iVar2 = FUN_00000cbc(), iVar2 == 0)) {
        iVar2 = FUN_00000d64();
        if (iVar2 != 0) {
          local_c = 2;
        }
      }
      else {
        local_c = 3;
      }
    }
    else {
      iVar2 = FUN_00000c34();
      if (iVar2 == 0) {
        iVar2 = FUN_00000c6c();
        if (iVar2 != 0) {
          local_c = 7;
        }
      }
      else {
        local_c = 5;
      }
    }
  }
  else {
    local_c = 1;
  }
  if (*puVar1 != 'D') {
    local_c = 1;
  }
  if (puVar1[1] != 'J') {
    local_c = 1;
  }
  if (puVar1[2] != 'M') {
    local_c = 1;
  }
  if (puVar1[3] != 'M') {
    local_c = 1;
  }
  if (puVar1[4] != 'I') {
    local_c = 1;
  }
  if (puVar1[5] != 'D') {
    local_c = 1;
  }
  if (DAT_20040000 == -1) {
    local_c = 1;
  }
  if (DAT_20040002 == -1) {
    local_c = 1;
  }
  if (*(short *)PTR_DAT_00000cb8 == -1) {
    local_c = 1;
  }
  if (*(short *)(PTR_DAT_00000cb8 + 2) == -1) {
    local_c = 1;
  }
  return local_c;
}


// ===== boot_loader @ 20004000 (query 0x20004000)

undefined4 boot_loader(int param_1)

{
  byte bVar1;
  undefined *puVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  FUN_20004072(0xc000000,0x800000);
  for (puVar4 = &DAT_fff80000; puVar2 = PTR_FUN_2000420c, puVar4 < (undefined4 *)0xfff8f000;
      puVar4 = puVar4 + 1) {
    *puVar4 = 0;
  }
  (*(code *)PTR_FUN_2000420c)(PTR_PTR_20004208,PTR_PTR_20004204,0x800);
  (*(code *)puVar2)(PTR_LAB_20004214,PTR_LAB_20004210,0x800);
  (*(code *)puVar2)(PTR_LAB_2000421c,PTR_LAB_20004220,(int)PTR_PTR_20004218 - (int)PTR_LAB_2000421c)
  ;
  bVar1 = PDDRL;
  PDDRL = bVar1 | 8;
  if (param_1 == 1) {
    uVar3 = (*(code *)puVar2)(PTR_LAB_20004228,PTR_main_stub_20004224,0x1000);
    bVar1 = PDDRL;
    PDDRL = bVar1 | 0x20;
  }
  else {
    uVar3 = (*(code *)puVar2)(PTR_DAT_20004230,PTR_main_stub_2000422c,0x1000);
  }
  return uVar3;
}


// ===== main_stub @ 0c000000 (query 0x0C000000)

undefined4 main_stub(undefined4 param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = DAT_0c0001f4;
  FUN_0c00006a(PTR_LAB_0c0001fc,PTR_FUN_0c000200,
               ((uint)PTR_DAT_0c0001f8 & DAT_0c0001f4) - ((uint)PTR_LAB_0c0001fc & DAT_0c0001f4));
  FUN_0c00006a(PTR_DAT_0c000208,PTR_DAT_0c00020c,
               ((uint)PTR_DAT_0c000204 & uVar1) - ((uint)PTR_DAT_0c000208 & uVar1));
  FUN_0c00006a(PTR_DAT_0c000214,PTR_DAT_0c000218,
               ((uint)PTR_PTR_0c000210 & uVar1) - ((uint)PTR_DAT_0c000214 & uVar1));
  FUN_0c00006a(PTR_PTR_0c000220,PTR_DAT_0c000224,(int)PTR_PTR_0c00021c - (int)PTR_PTR_0c000220);
  FUN_0c00006a(PTR_DAT_0c00022c,PTR_FUN_0c000230,(int)PTR_PTR_0c000228 - (int)PTR_DAT_0c00022c);
  FUN_0c00006a(PTR_PTR_0c000238,PTR_DAT_0c00023c,(int)PTR_DAT_0c000234 - (int)PTR_PTR_0c000238);
  FUN_0c00006a(PTR_DAT_0c000244,PTR_DAT_0c000248,(int)PTR_PTR_0c000240 - (int)PTR_DAT_0c000244);
  uVar2 = (*(code *)PTR_main_entry_0c00024c)(param_1);
  return uVar2;
}


