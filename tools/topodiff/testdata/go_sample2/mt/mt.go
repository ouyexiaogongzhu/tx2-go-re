// Method-resolution sample: pointer-receiver methods must join against ORIG
// names of the form tx2/mt.(*Runner).Start.
package mt

type Runner struct{}

func (r *Runner) Start() {
	r.step()
}

func (r *Runner) step() {}

func Launch() {
	r := &Runner{}
	r.Start()
}
