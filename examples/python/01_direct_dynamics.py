"""Direct Python consumer; scientific results come from C23, not Python."""

from vmar_adtr import Sample, analyze

states = (
    Sample(1, .120, .90, .10),
    Sample(2, .080, .65, .10),
    Sample(3, .050, .40, .08),
    Sample(4, .030, .22, .08),
    Sample(5, .020, .10, .05),
)

with analyze(states, run_id="direct-f4-demo", variable_id="loss",
             dataset_id="adtr-r-original", source_engine="python-consumer") as report:
    print(f"ABI=1.0 transitions={int(report.metric('transitions'))} "
          f"L4={int(report.metric('level4_present'))} "
          f"L5={int(report.metric('level5_present'))} "
          f"coupling={report.text('coupling_class')}")
