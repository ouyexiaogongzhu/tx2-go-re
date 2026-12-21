
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_814b60(undefined4 param_1,undefined8 param_2,undefined8 param_3)

{
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  double in_stack_00000008;
  double in_stack_00000010;
  double in_stack_00000018;
  double in_stack_00000020;
  double in_stack_00000028;
  double in_stack_00000030;
  undefined4 uStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  undefined8 uStack_20;
  float fStack_18;
  undefined4 uStack_14;
  
  while (&uStack_30 <= *(undefined4 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  fStack_2c = (float)in_stack_00000008;
  fStack_28 = (float)in_stack_00000010;
  fStack_24 = (float)in_stack_00000018;
  uStack_20 = CONCAT44((float)in_stack_00000028,(float)in_stack_00000020);
  _fStack_18 = CONCAT44((sdword)((uint)in_XMM15_Qa >> 0x20),(float)in_stack_00000030);
  uStack_30 = param_1;
  func_803bc0(tx2_internal_config_AvatarSightAlterPosMsgID,param_1,
              _tx2_internal_config_AvatarSightAlterPosSubIdx,&uStack_30,0x1c,0x28,param_2,param_3);
  return;
}

