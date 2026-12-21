
void func_96f320(undefined8 param_1,undefined8 param_2,int param_3)

{
  uint uVar1;
  undefined8 extraout_RAX;
  byte *extraout_RCX;
  int extraout_RCX_00;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  undefined1 uVar2;
  undefined8 uVar3;
  byte bVar4;
  uint extraout_R8;
  undefined *puVar5;
  undefined8 extraout_R9;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar6 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x28)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      uVar1 = *(uint *)(param_3 + 0x18);
      if ((int)uVar1 < 2) {
        bVar4 = 0;
        uVar2 = 0;
        goto LAB_0096f37b;
      }
      if (uVar1 - 2 < uVar1) break;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f649;
      func_0x00465340(uVar1 - 2,param_2,uVar1);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xa8);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x96f65e;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
  } while( true );
  bVar4 = *(byte *)((uVar1 - 2) + *(int *)(param_3 + 0x10));
  uVar2 = *(undefined1 *)((uVar1 - 1) + *(int *)(param_3 + 0x10));
LAB_0096f37b:
  *(uint *)((int)register0x00000020 + -0x78) = uVar1;
  *(undefined8 *)((int)register0x00000020 + 8) = param_1;
  *(undefined8 *)((int)register0x00000020 + -0x70) = param_2;
  *(undefined1 *)((int)register0x00000020 + -0x79) = uVar2;
  if (bVar4 < 6) {
    if (3 < bVar4) {
      if (bVar4 == 4) {
        uVar3 = 6;
        puVar5 = &UNK_00cd2dd7;
      }
      else {
        uVar3 = 6;
        puVar5 = &UNK_00cd30e3;
      }
      goto LAB_0096f460;
    }
    if (bVar4 == 0) {
      uVar3 = 6;
      puVar5 = &UNK_00cd3407;
      goto LAB_0096f460;
    }
    if (bVar4 == 3) {
      uVar3 = 6;
      puVar5 = &UNK_00cd2dd1;
      goto LAB_0096f460;
    }
  }
  else {
    if (bVar4 < 8) {
      if (bVar4 == 6) {
        uVar3 = 6;
        puVar5 = &UNK_00cd359f;
      }
      else {
        uVar3 = 6;
        puVar5 = &UNK_00cd33bf;
      }
      goto LAB_0096f460;
    }
    if (bVar4 == 0x10) {
      uVar3 = 10;
      puVar5 = &UNK_00cd6554;
      goto LAB_0096f460;
    }
    if (bVar4 == 0x11) {
      uVar3 = 6;
      puVar5 = &UNK_00cd2fc3;
      goto LAB_0096f460;
    }
  }
  uVar3 = 1;
  puVar5 = &UNK_00cd071f;
LAB_0096f460:
  *(int *)((int)register0x00000020 + 0x18) = param_3;
  *(undefined1 **)((int)register0x00000020 + -0xb8) = unaff_RBP;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f48f;
  uVar3 = func_0x00465630(uVar3,param_2,param_3,(undefined1 *)((int)register0x00000020 + -0x88),
                          uVar2,bVar4,puVar5);
  bVar4 = *extraout_RCX;
  *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42ea0;
  *(undefined **)((int)register0x00000020 + -0x50) = &runtime_staticuint64s + (uint)bVar4 * 8;
  *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42ea0;
  *(undefined **)((int)register0x00000020 + -0x40) =
       &runtime_staticuint64s + (extraout_R8 & 0xff) * 8;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f4cf;
  uVar3 = func_0x0040ab80(extraout_R9,uVar3);
  *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
  *(undefined8 *)((int)register0x00000020 + -0x30) = uVar3;
  *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42ea0;
  *(undefined **)((int)register0x00000020 + -0x20) =
       &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x79) * 8;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f514;
  uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x78));
  *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
  *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f549;
  auVar6 = func_0x004cc9c0(&UNK_00d62ef0,0xfb,(undefined1 *)((int)register0x00000020 + -0x58),5,5);
  uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f568;
  func_0x00530e00(uVar3,auVar6._0_8_,auVar6._8_8_);
  *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
  bVar4 = **(byte **)((int)register0x00000020 + 0x18);
  *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42ea0;
  *(undefined **)((int)register0x00000020 + -0x60) = &runtime_staticuint64s + (uint)bVar4 * 8;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f5b3;
  auVar6 = func_0x004cc9c0(&UNK_00cf65ee,0x1c,(undefined1 *)((int)register0x00000020 + -0x68),1,1);
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f5cb;
  func_0x0096f680(*(undefined8 *)((int)register0x00000020 + 8),
                  *(undefined8 *)((int)register0x00000020 + -0x70),auVar6._0_8_,auVar6._8_8_);
  *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
  *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
  bVar4 = **(byte **)((int)register0x00000020 + 0x18);
  *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42ea0;
  *(undefined **)((int)register0x00000020 + -0x60) = &runtime_staticuint64s + (uint)bVar4 * 8;
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f616;
  auVar6 = func_0x004cc9c0(&UNK_00cf65ee,0x1c,(undefined1 *)((int)register0x00000020 + -0x68),1,1);
  *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x96f62e;
  func_0x00a2c660(*(undefined8 *)((int)register0x00000020 + 8),
                  *(undefined8 *)((int)register0x00000020 + -0x70),auVar6._0_8_,auVar6._8_8_);
  return;
}

