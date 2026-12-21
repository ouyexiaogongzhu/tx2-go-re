
void func_801000(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9)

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
  undefined8 extraout_R9;
  undefined8 extraout_R10;
  undefined8 extraout_R11;
  int unaff_R14;
  undefined1 auVar5 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      *(undefined4 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_9;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_8;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801054;
      auVar5 = func_0x00805240(param_4,param_5,param_6,param_7);
      *(int *)((int)register0x00000020 + -0x28) = auVar5._0_8_;
      *(int *)((int)register0x00000020 + -0x38) = auVar5._8_8_;
      iVar1 = auVar5._8_8_ + 7;
      *(int *)((int)register0x00000020 + -0x30) = iVar1;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801076;
      puVar2 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,iVar1);
      uVar3 = *(uint *)((int)register0x00000020 + -0x30);
      if (3 < uVar3) {
        *puVar2 = *(undefined4 *)((int)register0x00000020 + 8);
        if (4 < uVar3) {
          *(char *)(puVar2 + 1) = (char)*(undefined8 *)((int)register0x00000020 + 0x10);
          if (5 < uVar3) {
            *(char *)((int)puVar2 + 5) = (char)*(undefined8 *)((int)register0x00000020 + 0x18);
            if (6 < uVar3) {
              iVar1 = *(int *)((int)register0x00000020 + -0x38);
              *(char *)((int)puVar2 + 6) = (char)iVar1;
              iVar4 = (uint)((dword)(-iVar1 >> 0x3f) & 7) + (int)puVar2;
              if (*(int *)((int)register0x00000020 + -0x28) != iVar4) {
                *(undefined4 **)((int)register0x00000020 + -0x20) = puVar2;
                *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8010eb;
                func_0x00465cc0(iVar4,*(int *)((int)register0x00000020 + -0x28),iVar1);
                puVar2 = *(undefined4 **)((int)register0x00000020 + -0x20);
                uVar3 = *(uint *)((int)register0x00000020 + -0x30);
              }
              *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80110f;
              func_7fe100(0xffffff81,puVar2,uVar3,uVar3,
                          *(undefined8 *)((int)register0x00000020 + -0x18),
                          *(undefined8 *)((int)register0x00000020 + -0x10));
              return;
            }
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801125;
            func_0x00465340(6);
          }
          *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80112f;
          func_0x00465340(5);
        }
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801139;
        func_0x00465340(4);
      }
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801145;
      param_1 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x68);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_8 = extraout_R10;
      param_9 = extraout_R11;
    }
    *(undefined4 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x801177;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
    param_8 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_9 = *(undefined8 *)((int)register0x00000020 + 0x48);
  } while( true );
}

