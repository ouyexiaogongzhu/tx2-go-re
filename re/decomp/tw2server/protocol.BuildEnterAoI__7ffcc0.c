
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
func_7ffcc0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
           undefined8 param_5)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined8 uVar3;
  int iVar4;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      if (DAT_01974360 != '\0') {
        return 0;
      }
      *(undefined4 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_4;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_3;
      iVar4 = _DAT_019743c8;
      if (_DAT_019743c8 != 4) {
        iVar4 = 5;
      }
      *(int *)((int)register0x00000020 + -0x28) = iVar4;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7ffd29;
      puVar1 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,iVar4);
      uVar2 = *(uint *)((int)register0x00000020 + -0x28);
      if (3 < uVar2) {
        *(undefined4 **)((int)register0x00000020 + -0x20) = puVar1;
        *puVar1 = *(undefined4 *)((int)register0x00000020 + 8);
        if (4 < (int)uVar2) {
          *(char *)(puVar1 + 1) = (char)*(undefined8 *)((int)register0x00000020 + 0x10);
        }
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7ffd66;
        uVar2 = func_0x007fefe0(&UNK_00cd4a16,8,_tx2_internal_protocol_CIEnterAoI);
        if (-1 < (int)*(uint *)((int)register0x00000020 + 0x28)) {
          uVar2 = *(uint *)((int)register0x00000020 + 0x28) & 0xff;
        }
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7ffd94;
        uVar3 = func_7fe440(uVar2,*(undefined8 *)((int)register0x00000020 + -0x20),
                            *(undefined8 *)((int)register0x00000020 + -0x28),
                            *(undefined8 *)((int)register0x00000020 + -0x28),
                            *(undefined8 *)((int)register0x00000020 + -0x18),
                            *(undefined8 *)((int)register0x00000020 + -0x10));
        return uVar3;
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7ffdb9;
      param_1 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x58);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x7ffdd7;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

