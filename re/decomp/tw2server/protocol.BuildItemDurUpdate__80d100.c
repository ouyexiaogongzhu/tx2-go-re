
/* WARNING: Removing unreachable block (ram,0x0080d172) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80d100(undefined4 param_1,undefined1 param_2,undefined2 param_3,undefined2 param_4,
                undefined4 param_5,undefined8 param_6,undefined8 param_7)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined1 uStack_21;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_21 = param_2;
  uStack_20 = param_3;
  uStack_1e = param_4;
  uStack_1c = param_5;
  func_803bc0(tx2_internal_config_AvatarItemDurUpdateMsgID,param_1,
              _tx2_internal_config_AvatarItemDurUpdateSubIdx,&uStack_21,9,9,param_6,param_7);
  return;
}

