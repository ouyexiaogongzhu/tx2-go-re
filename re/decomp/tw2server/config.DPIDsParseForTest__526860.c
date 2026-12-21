
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_526860(undefined8 param_1,undefined8 param_2)

{
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000008;
  
  uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  _DAT_01980148 = in_XMM15_Qa;
  _DAT_01980150 = in_XMM15_Qb;
  if (_runtime_writeBarrier == 0) {
    _tx2_internal_config_dpDropped = 0;
  }
  else {
    func_0x00464fa0(uStack0000000000000008,param_2,0,&tx2_internal_config_dpDropped);
  }
  func_0x005263e0();
  return;
}

