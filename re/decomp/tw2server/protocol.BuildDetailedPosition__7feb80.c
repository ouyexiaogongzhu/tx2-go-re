
void func_7feb80(double param_1,double param_2,double param_3,undefined4 param_4,undefined8 param_5,
                undefined8 param_6,undefined8 param_7)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *unaff_RBP;
  uint extraout_RSI;
  undefined8 extraout_RDI;
  int unaff_R14;
  double extraout_XMM0_Qa;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x34) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x2c) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
      *(undefined4 *)((int)register0x00000020 + -0x34) = param_4;
      iVar2 = 0;
      while( true ) {
        if (2 < iVar2) {
          *(undefined8 *)((int)register0x00000020 + 0x50) = param_7;
          *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
          *(undefined8 *)((int)register0x00000020 + -0x18) = param_5;
          *(float *)((int)register0x00000020 + -0x24) = (float)param_3;
          *(float *)((int)register0x00000020 + -0x20) = (float)param_2;
          *(float *)((int)register0x00000020 + -0x1c) = (float)param_1;
          *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fec45;
          uVar3 = func_0x007fefe0(&UNK_00cdf093,0x10,0x33);
          if (-1 < (int)*(uint *)((int)register0x00000020 + 0x50)) {
            uVar3 = *(uint *)((int)register0x00000020 + 0x50) & 0xff;
          }
          *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fec73;
          func_7fe440(uVar3,(undefined1 *)((int)register0x00000020 + -0x34),0x1c,0x1c,
                      *(undefined8 *)((int)register0x00000020 + -0x18),
                      *(undefined8 *)((int)register0x00000020 + -0x10));
          return;
        }
        uVar3 = iVar2 * 4 + 4;
        if (0x1c < uVar3) goto LAB_007fec8a;
        iVar1 = iVar2 * 4 + -0x18;
        if ((uint)-iVar1 < 3 || iVar1 == -3) break;
        *(float *)((int)register0x00000020 + ((iVar1 >> 0x3f & uVar3) - 0x34)) =
             (float)*(double *)((int)register0x00000020 + iVar2 * 8 + 8);
        iVar2 = iVar2 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fec8a;
      func_0x00465340(3,param_5,-iVar1);
      param_5 = extraout_RBX;
      uVar3 = extraout_RSI;
LAB_007fec8a:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fec97;
      param_4 = func_0x00465400(uVar3,param_5,0x1c);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x68);
      param_6 = extraout_RCX;
      param_5 = extraout_RBX_00;
      param_7 = extraout_RDI;
      param_1 = extraout_XMM0_Qa;
    }
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(double *)((int)register0x00000020 + 0x28) = param_1;
    *(double *)((int)register0x00000020 + 0x30) = param_2;
    *(double *)((int)register0x00000020 + 0x38) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x7fecc5;
    func_0x00462c60();
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_1 = *(double *)((int)register0x00000020 + 0x28);
    param_2 = *(double *)((int)register0x00000020 + 0x30);
    param_3 = *(double *)((int)register0x00000020 + 0x38);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x48);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x50);
  } while( true );
}

