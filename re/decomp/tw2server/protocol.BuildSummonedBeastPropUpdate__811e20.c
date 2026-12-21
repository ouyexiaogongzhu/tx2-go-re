
void func_811e20(uint param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_c;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_1 = param_1 & 0xffffffff;
  }
  uStack_c = param_2;
  func_8113a0(param_1,0x2e,&uStack_c,4,4,param_3,param_4);
  return;
}

