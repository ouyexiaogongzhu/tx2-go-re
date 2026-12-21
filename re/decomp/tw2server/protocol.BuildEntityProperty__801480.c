
void func_801480(undefined4 param_1,int param_2,undefined8 param_3,int param_4,undefined8 param_5,
                undefined8 param_6,undefined8 param_7)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined8 extraout_RCX;
  int iVar3;
  int extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  int extraout_RDI;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 < 0x40) {
        *(undefined4 *)((int)register0x00000020 + 8) = param_1;
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(int *)((int)register0x00000020 + 0x20) = param_4;
        *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
        *(undefined8 *)((int)register0x00000020 + -0x10) = param_7;
        *(undefined8 *)((int)register0x00000020 + -0x18) = param_6;
        *(int *)((int)register0x00000020 + -0x28) = param_4 + 4;
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x8014df;
        puVar1 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,param_4 + 4);
        uVar2 = *(uint *)((int)register0x00000020 + -0x28);
        if (3 < uVar2) {
          *puVar1 = *(undefined4 *)((int)register0x00000020 + 8);
          iVar3 = (uint)((dword)(-*(int *)((int)register0x00000020 + 0x20) >> 0x3f) & 4) +
                  (int)puVar1;
          if (*(int *)((int)register0x00000020 + 0x18) != iVar3) {
            *(undefined4 **)((int)register0x00000020 + -0x20) = puVar1;
            *(undefined8 *)((int)register0x00000020 + -0x60) = 0x801525;
            func_0x00465cc0(iVar3,*(int *)((int)register0x00000020 + 0x18),
                            *(int *)((int)register0x00000020 + 0x20));
            puVar1 = *(undefined4 **)((int)register0x00000020 + -0x20);
            uVar2 = *(uint *)((int)register0x00000020 + -0x28);
          }
          *(undefined8 *)((int)register0x00000020 + -0x60) = 0x801556;
          func_7fe100((dword)*(undefined8 *)((int)register0x00000020 + 0x10) & 0x3f | 0xc0,puVar1,
                      uVar2,uVar2,*(undefined8 *)((int)register0x00000020 + -0x18),
                      *(undefined8 *)((int)register0x00000020 + -0x10));
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x80156b;
        func_0x00465340(3);
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x80157e;
      param_1 = func_0x004371a0(&UNK_00c42c20,&UNK_01011060);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x58);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(int *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x8015a6;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(int *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

