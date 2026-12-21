
void func_800e80(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined8 extraout_RCX;
  int iVar4;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  int unaff_R14;
  undefined1 auVar5 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -8)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined4 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800ed7;
      auVar5 = func_0x0044efe0((undefined1 *)((int)register0x00000020 + -0x48),param_3,param_4);
      *(int *)((int)register0x00000020 + -0x28) = auVar5._0_8_;
      *(int *)((int)register0x00000020 + -0x58) = auVar5._8_8_;
      iVar1 = auVar5._8_8_ + 6;
      *(int *)((int)register0x00000020 + -0x50) = iVar1;
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800ef9;
      puVar2 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,iVar1);
      uVar3 = *(uint *)((int)register0x00000020 + -0x50);
      if (3 < uVar3) {
        *puVar2 = *(undefined4 *)((int)register0x00000020 + 8);
        if (4 < uVar3) {
          *(char *)(puVar2 + 1) = (char)*(undefined8 *)((int)register0x00000020 + 0x10);
          if (5 < uVar3) {
            iVar1 = *(int *)((int)register0x00000020 + -0x58);
            *(char *)((int)puVar2 + 5) = (char)iVar1;
            iVar4 = (uint)((dword)(-iVar1 >> 0x3f) & 6) + (int)puVar2;
            if (*(int *)((int)register0x00000020 + -0x28) != iVar4) {
              *(undefined4 **)((int)register0x00000020 + -0x20) = puVar2;
              *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800f65;
              func_0x00465cc0(iVar4,*(int *)((int)register0x00000020 + -0x28),iVar1);
              puVar2 = *(undefined4 **)((int)register0x00000020 + -0x20);
              uVar3 = *(uint *)((int)register0x00000020 + -0x50);
            }
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800f89;
            func_7fe100(0xffffff80,puVar2,uVar3,uVar3,
                        *(undefined8 *)((int)register0x00000020 + -0x18),
                        *(undefined8 *)((int)register0x00000020 + -0x10));
            return;
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800fa5;
          func_0x00465340(5);
        }
        *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800faf;
        func_0x00465340(4);
      }
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x800fb9;
      param_1 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x88);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x800fdc;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
  } while( true );
}

