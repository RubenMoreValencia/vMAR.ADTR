"""Non-interventive fixed-objective measurements of a fitted-Q learner.

Uses the public vMAR.MLP.RL C23-backed Python functions. A Bellman probe is
constructed ONCE before learning; its inputs and targets are held fixed.
TD-RMSE is never represented as a gradient norm.
"""

from __future__ import annotations

import math


class FrozenBellmanProbe:
    """Read-only C23 loss/gradient probe for held-out RL transitions.

    `native`, `online`, and `target` follow the public vMAR.MLP.RL API.
    `transitions` must be excluded from the training replay buffer.
    """

    def __init__(self, native, online, target, transitions, *, gamma=0.9):
        rows = tuple(transitions)
        if len(rows) < 4:
            raise ValueError("F5 requires at least four held-out transitions")
        if not isinstance(gamma, (int, float)) or not math.isfinite(gamma) or not 0 <= gamma <= 1:
            raise ValueError("gamma must be a finite discount in [0,1]")
        if online.input_width != target.input_width or online.output_width != target.output_width:
            raise ValueError("Online and target probe architectures differ")
        self._obs = tuple(tuple(t.observation) for t in rows)
        self._actions = tuple(t.action for t in rows)
        self._targets = tuple(float(v) for v in native.bellman_targets(
            rows,
            [target.predict(t.next_observation) if not t.terminated
             else [0.0] * online.output_width for t in rows],
            gamma,
        ))
        self._full_targets = tuple(tuple(v) for v in native.full_targets(
            rows, [online.predict(o) for o in self._obs], self._targets,
        ))
        self._width = online.output_width

    @property
    def count(self):
        return len(self._obs)

    def measure(self, online):
        """Return authentic C23 probe loss/gradient without updating weights."""
        if online.output_width != self._width:
            raise ValueError("Probe output width changed")
        loss, gradient = online.loss_gradient(self._obs, self._full_targets)
        norm = math.sqrt(sum(float(g) ** 2 for g in gradient))
        q = [online.predict(obs) for obs in self._obs]
        td_rmse = math.sqrt(sum(
            (float(q[i][act]) - self._targets[i]) ** 2
            for i, act in enumerate(self._actions)
        ) / len(q))
        preferred = [max(range(self._width), key=lambda j: row[j]) for row in q]
        gap = sum(
            sorted((float(v) for v in row), reverse=True)[0] -
            sorted((float(v) for v in row), reverse=True)[1]
            for row in q
        ) / len(q) if self._width >= 2 else 0.0
        result = dict(
            probe_loss=float(loss), gradient_norm=norm,
            heldout_td_rmse=td_rmse,
            greedy_action0_fraction=preferred.count(0) / len(preferred),
            greedy_actions=tuple(preferred), q_gap_mean=gap,
        )
        if any(not math.isfinite(v) for key, v in result.items()
               if key != "greedy_actions"):
            raise ValueError("Nonfinite F5 probe observation")
        return result
