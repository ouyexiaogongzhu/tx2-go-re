
void func_800580(undefined4 param_1,undefined1 *param_2,int param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,byte param_7,undefined8 param_8)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int extraout_RCX;
  uint uVar6;
  uint extraout_RBX;
  uint extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 uVar7;
  undefined1 *extraout_RBX_02;
  undefined1 *unaff_RBP;
  uint extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 uVar8;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RDI;
  uint extraout_R8;
  uint uVar9;
  undefined8 extraout_R8_00;
  byte extraout_R9B;
  undefined8 extraout_R10;
  int unaff_R14;
  undefined1 auVar10 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined1 **)((int)register0x00000020 + 0x10) = param_2;
      *(undefined4 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x30) = param_8;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_5;
      if (param_2 == (undefined1 *)0x0) {
        *(undefined1 *)((int)register0x00000020 + -0x49) = 0;
        *(undefined1 *)((int)register0x00000020 + -0x49) = 0;
        param_3 = 1;
        param_2 = (undefined1 *)((int)register0x00000020 + -0x49);
      }
      *(int *)((int)register0x00000020 + -0x38) = param_3;
      *(undefined1 **)((int)register0x00000020 + -0x20) = param_2;
      *(uint *)((int)register0x00000020 + -0x48) = (uint)param_7;
      iVar1 = (uint)param_7 + param_3 + 4;
      *(int *)((int)register0x00000020 + -0x40) = iVar1;
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x800605;
      auVar10 = func_0x0044af40(&UNK_00c42ea0,iVar1,iVar1);
      uVar7 = auVar10._8_8_;
      puVar2 = auVar10._0_8_;
      iVar1 = *(int *)((int)register0x00000020 + -0x38);
      iVar4 = *(int *)((int)register0x00000020 + -0x48);
      if (iVar4 == 0) {
        uVar3 = *(uint *)((int)register0x00000020 + -0x40);
        uVar6 = 0;
LAB_00800640:
        if (uVar6 <= uVar3) {
          iVar4 = (iVar4 + iVar1) - uVar6;
          uVar9 = iVar4 + 4;
          if (3 < uVar9) {
            *(undefined4 *)(puVar2 + ((int)-uVar9 >> 0x3f & uVar6)) =
                 *(undefined4 *)((int)register0x00000020 + 8);
            uVar9 = uVar6 + 4;
            if (uVar9 <= uVar3) {
              *(undefined1 **)((int)register0x00000020 + -0x28) = puVar2;
              iVar5 = iVar4;
              if (iVar1 < iVar4) {
                iVar5 = iVar1;
              }
              if (*(undefined1 **)((int)register0x00000020 + -0x20) !=
                  puVar2 + (uVar9 & -iVar4 >> 0x3f)) {
                *(undefined8 *)((int)register0x00000020 + -0x88) = 0x8006ae;
                func_0x00465cc0(puVar2 + (uVar9 & -iVar4 >> 0x3f),
                                *(undefined1 **)((int)register0x00000020 + -0x20),iVar5);
              }
              *(undefined8 *)((int)register0x00000020 + -0x88) = 0x8006c5;
              uVar3 = func_0x007fefe0(&UNK_00cd926b,0xc,0xb);
              if (-1 < (int)*(uint *)((int)register0x00000020 + -0x30)) {
                uVar3 = *(uint *)((int)register0x00000020 + -0x30) & 0xff;
              }
              *(undefined8 *)((int)register0x00000020 + -0x88) = 0x8006f0;
              func_7fe100(uVar3,*(undefined8 *)((int)register0x00000020 + -0x28),
                          *(undefined8 *)((int)register0x00000020 + -0x40),
                          *(undefined8 *)((int)register0x00000020 + -0x40),
                          *(undefined8 *)((int)register0x00000020 + -0x18),
                          *(undefined8 *)((int)register0x00000020 + -0x10));
              return;
            }
            *(undefined8 *)((int)register0x00000020 + -0x88) = 0x800705;
            func_0x00465400(uVar9,uVar6,uVar3);
            uVar6 = extraout_RBX;
            uVar9 = extraout_R8;
          }
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x800712;
          func_0x00465340(3,uVar6,uVar9);
          uVar6 = extraout_RBX_00;
          uVar3 = extraout_RSI;
        }
        *(undefined8 *)((int)register0x00000020 + -0x88) = 0x80071d;
        func_0x00465400(uVar6,uVar6,uVar3);
        uVar7 = extraout_RBX_01;
        uVar8 = extraout_RSI_00;
      }
      else {
        uVar3 = *(uint *)((int)register0x00000020 + -0x40);
        uVar8 = 0;
        if (uVar3 != 0) {
          *puVar2 = 0;
          uVar6 = 1;
          goto LAB_00800640;
        }
      }
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x800727;
      param_1 = func_0x00465340(0,uVar7,uVar8);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x80);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_02;
      param_5 = extraout_RSI_01;
      param_4 = extraout_RDI;
      param_6 = extraout_R8_00;
      param_8 = extraout_R10;
      param_7 = extraout_R9B;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(undefined1 **)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(byte *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_8;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x800754;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(undefined1 **)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(byte *)((int)register0x00000020 + 0x38);
    param_8 = *(undefined8 *)((int)register0x00000020 + 0x40);
  } while( true );
}

