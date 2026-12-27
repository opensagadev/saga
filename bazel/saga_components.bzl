"""Small source grouping helper for SAGA's C/C++ builds."""

load("@rules_cc//cc:cc_library.bzl", "cc_library")

def saga_component_libraries(
        name_prefix,
        engine_dirs,
        root_sources,
        sources,
        headers,
        textual_headers,
        copts,
        defines,
        deps,
        link_order = [],
        target_compatible_with = []):
    """Create archives of the top-level source components, in link order.

    Sources named in link_order link first, in that order; a component whose
    sources are not consecutive there gets one archive per consecutive run.
    The remaining sources follow, grouped by component. An entry starting with
    ":" is a label linked at that point.
    """
    components = [("root", root_sources + [source for source in sources if source.startswith("host/")])]
    components += [
        (directory.lower(), [source for source in sources if source.startswith(directory + "/")])
        for directory in engine_dirs
    ]

    component_of = {}
    for component, component_sources in components:
        for source in component_sources:
            component_of[source] = component
    ordered = [entry for entry in link_order if entry in component_of or entry.startswith(":")]
    listed = {source: True for source in ordered}
    for component, component_sources in components:
        ordered += [source for source in component_sources if source not in listed]

    runs = []
    for source in ordered:
        component = component_of.get(source, source)
        if runs and runs[-1][0] == component:
            runs[-1][1].append(source)
        else:
            runs.append((component, [source]))

    labels = []
    run_counts = {}
    for component, component_sources in runs:
        if component.startswith(":"):
            labels.append(component)
            continue
        count = run_counts.get(component, 0)
        run_counts[component] = count + 1
        name = name_prefix + "_" + component
        if count:
            name += "_" + str(count)
        cc_library(
            name = name,
            srcs = component_sources,
            hdrs = headers,
            copts = copts,
            defines = defines,
            includes = ["."],
            linkstatic = True,
            local_defines = ["__FILENAME__=__FILE__"],
            target_compatible_with = target_compatible_with,
            textual_hdrs = textual_headers,
            deps = deps,
            alwayslink = True,
        )
        labels.append(":" + name)
    return labels
