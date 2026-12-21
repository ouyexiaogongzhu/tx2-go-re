
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_7fe9e0(double param_1,double param_2,double param_3,undefined4 param_4,uint param_5,
                undefined4 param_6,undefined8 param_7,undefined8 param_8,undefined8 param_9)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_ECX;
  uint extraout_RBX;
  uint extraout_RBX_00;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  uint extraout_R9;
  int unaff_R14;
  double extraout_XMM0_Qa;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x3c) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x34) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
      *(undefined4 *)((int)register0x00000020 + -0x3c) = param_4;
      *(sdword *)((int)register0x00000020 + -0x38) = (sdword)param_5;
      *(undefined4 *)((int)register0x00000020 + -0x34) = param_6;
      iVar2 = 0;
      while( true ) {
        if (2 < iVar2) {
          *(undefined8 *)((int)register0x00000020 + 0x58) = param_9;
          *(undefined8 *)((int)register0x00000020 + -0x10) = param_8;
          *(undefined8 *)((int)register0x00000020 + -0x18) = param_7;
          *(float *)((int)register0x00000020 + -0x24) = (float)param_3;
          *(float *)((int)register0x00000020 + -0x20) = (float)param_2;
          *(float *)((int)register0x00000020 + -0x1c) = (float)param_1;
          *(undefined8 *)((int)register0x00000020 + -0x78) = 0x7feab4;
          uVar3 = func_0x007fefe0(&UNK_00cdb9da,0xe,_tx2_internal_protocol_CIForcedPosition);
          if (-1 < (int)*(uint *)((int)register0x00000020 + 0x58)) {
            uVar3 = *(uint *)((int)register0x00000020 + 0x58) & 0xff;
          }
          *(undefined8 *)((int)register0x00000020 + -0x78) = 0x7feae5;
          func_7fe440(uVar3,(undefined1 *)((int)register0x00000020 + -0x3c),0x24,0x24,
                      *(undefined8 *)((int)register0x00000020 + -0x18),
                      *(undefined8 *)((int)register0x00000020 + -0x10));
          return;
        }
        uVar3 = iVar2 * 4 + 0xc;
        if (0x24 < uVar3) goto LAB_007feafc;
        iVar1 = iVar2 * 4 + -0x18;
        if ((uint)-iVar1 < 3 || iVar1 == -3) break;
        *(float *)((int)register0x00000020 + ((iVar1 >> 0x3f & uVar3) - 0x3c)) =
             (float)*(double *)((int)register0x00000020 + iVar2 * 8 + 8);
        iVar2 = iVar2 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x78) = 0x7feafc;
      func_0x00465340(3,param_5,-iVar1);
      param_5 = extraout_RBX;
      uVar3 = extraout_R9;
LAB_007feafc:
      *(undefined8 *)((int)register0x00000020 + -0x78) = 0x7feb09;
      param_4 = func_0x00465400(uVar3,param_5,0x24);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x70);
      param_5 = extraout_RBX_00;
      param_8 = extraout_RSI;
      param_7 = extraout_RDI;
      param_9 = extraout_R8;
      param_1 = extraout_XMM0_Qa;
      param_6 = extraout_ECX;
    }
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(sdword *)((int)register0x00000020 + 0x24) = (sdword)param_5;
    *(undefined4 *)((int)register0x00000020 + 0x28) = param_6;
    *(double *)((int)register0x00000020 + 0x30) = param_1;
    *(double *)((int)register0x00000020 + 0x38) = param_2;
    *(double *)((int)register0x00000020 + 0x40) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x7feb3c;
    func_0x00462c60();
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_5 = (uint)*(dword *)((int)register0x00000020 + 0x24);
    param_6 = *(undefined4 *)((int)register0x00000020 + 0x28);
    param_1 = *(double *)((int)register0x00000020 + 0x30);
    param_2 = *(double *)((int)register0x00000020 + 0x38);
    param_3 = *(double *)((int)register0x00000020 + 0x40);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x48);
    param_8 = *(undefined8 *)((int)register0x00000020 + 0x50);
    param_9 = *(undefined8 *)((int)register0x00000020 + 0x58);
  } while( true );
}

