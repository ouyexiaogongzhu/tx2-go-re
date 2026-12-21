
undefined8
func_7ffe00(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined8 param_4,
           undefined8 param_5)

{
  undefined8 uVar1;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_21;
  undefined4 uStack_1d;
  undefined1 uStack_19;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  if (DAT_01974360 == '\0') {
    uStack_21 = param_1;
    uStack_1d = param_2;
    uStack_19 = param_3;
    uStack_18 = param_5;
    uStack_10 = param_4;
    uVar1 = func_0x007fefe0(&UNK_00ce0a65,0x11,0xe);
    uVar1 = func_7fe440(uVar1,&uStack_21,9,9,uStack_10,uStack_18);
    return uVar1;
  }
  return 0;
}

