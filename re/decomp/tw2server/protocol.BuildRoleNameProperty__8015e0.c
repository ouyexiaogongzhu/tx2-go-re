
undefined8
func_8015e0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
           undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 uVar3;
  int iVar4;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int unaff_R14;
  undefined1 auVar5 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
      *(undefined4 *)((int)register0x00000020 + -0x3c) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_7;
      *(undefined8 *)((int)register0x00000020 + -0x80) = 0x801627;
      auVar5 = func_0x00805240(param_2,param_3,param_4,param_5);
      iVar4 = auVar5._8_8_;
      if (0xfe < iVar4) {
        *(undefined8 *)((int)register0x00000020 + -0x80) = 0x8016eb;
        func_0x004c9b40(&UNK_00cde037,0xf,0,0,0);
        return 0;
      }
      *(int *)((int)register0x00000020 + -0x30) = iVar4;
      *(int *)((int)register0x00000020 + -0x28) = auVar5._0_8_;
      *(int *)((int)register0x00000020 + -0x38) = iVar4 + 1;
      *(undefined8 *)((int)register0x00000020 + -0x80) = 0x801656;
      puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar4 + 1);
      iVar4 = *(int *)((int)register0x00000020 + -0x38);
      if (iVar4 != 0) {
        iVar1 = *(int *)((int)register0x00000020 + -0x30);
        *puVar2 = (char)iVar1;
        if (*(undefined1 **)((int)register0x00000020 + -0x28) !=
            puVar2 + ((dword)(-iVar1 >> 0x3f) & 1)) {
          *(undefined1 **)((int)register0x00000020 + -0x20) = puVar2;
          *(undefined8 *)((int)register0x00000020 + -0x80) = 0x80169a;
          func_0x00465cc0(puVar2 + ((dword)(-iVar1 >> 0x3f) & 1),
                          *(undefined1 **)((int)register0x00000020 + -0x28),iVar1);
          puVar2 = *(undefined1 **)((int)register0x00000020 + -0x20);
          iVar4 = *(int *)((int)register0x00000020 + -0x38);
        }
        *(undefined8 *)((int)register0x00000020 + -0x80) = 0x8016c5;
        uVar3 = func_801480(*(undefined4 *)((int)register0x00000020 + -0x3c),0x13,puVar2,iVar4,iVar4
                            ,*(undefined8 *)((int)register0x00000020 + -0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x18));
        return uVar3;
      }
      *(undefined8 *)((int)register0x00000020 + -0x80) = 0x801709;
      param_1 = func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x78);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x801731;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

