import Std

/-! Two kernel-checked ingredients of the sliding-window packing bounds for
MathOverflow 215343. The asymptotic count in the main paper is a written proof. -/
namespace WindowCrossings

/-- Includes time zero and time `N`. -/
def firstHit (F : Nat → Nat) (N u : Nat) : Option Nat :=
  (List.range (N+1)).find? (fun t => decide (u ≤ F t))

def bucket (F : Nat → Nat) (N u b : Nat) : Option Nat :=
  (firstHit F N u).map (fun s => s/b)

private theorem hit_spec {F : Nat → Nat} {N u s : Nat}
    (h : firstHit F N u = some s) : u ≤ F s ∧ ∀ t, t < s → F t < u := by
  obtain ⟨hs, i, hi, eq, before⟩ := List.find?_eq_some_iff_getElem.mp h
  have hi' : i = s := by simpa using eq
  rw [← hi'] at hs ⊢
  refine ⟨by simpa using hs, ?_⟩
  intro t ht
  simpa using before t ht

private theorem exists_hit {F : Nat → Nat} {N u t : Nat} (ht : t ≤ N) (hf : u ≤ F t) :
    ∃ s, firstHit F N u = some s ∧ s ≤ t := by
  cases h : firstHit F N u with
  | none =>
    have bad := List.find?_eq_none.mp h t (by simp; omega)
    simp [hf] at bad
  | some s =>
    refine ⟨s, rfl, ?_⟩
    by_cases hts : t < s
    · have := (hit_spec h).2 t hts
      omega
    · omega

private theorem same_bucket_lag {a b w : Nat} (hw : 0 < w) (h : a / w = b / w) :
    b ≤ a + (w-1) := by
  have eq := congrArg (fun k => w*k) h
  have ha := Nat.div_add_mod a w
  have hb := Nat.div_add_mod b w
  have hr := Nat.mod_lt b hw
  change w * (a / w) = w * (b / w) at eq
  omega

/-- A bound obeyed by every binary prefix-count path. -/
def UnitGrowth (F : Nat → Nat) := ∀ s t, F s ≤ F t + (s-t)

def prefixCount (word : Nat → Bool) : Nat → Nat
  | 0 => 0
  | t+1 => prefixCount word t + (if word t then 1 else 0)

private theorem prefix_mono (word : Nat → Bool) {s t : Nat} (h : s ≤ t) : prefixCount word s ≤ prefixCount word t := by
  induction t with
  | zero =>
    have eq : s = 0 := by omega
    simp [eq]
  | succ t ih =>
    by_cases eq : s = t+1
    · simp [eq]
    · have old := ih (by omega)
      cases bit : word t <;> simp [prefixCount, bit] <;> omega

theorem prefix_unitGrowth (word : Nat → Bool) : UnitGrowth (prefixCount word) := by
  intro s t
  induction s with
  | zero => simp [prefixCount]
  | succ s ih =>
    by_cases hs : s+1 ≤ t
    · have mono := prefix_mono word hs
      omega
    · cases h : word s <;> simp [prefixCount, h] <;> omega

/-- The inequality in `cover` says every count belongs to a level interval whose
upper end can absorb two rounding errors. In the paper `width u` is at most
`1+εu`, and a count assigned to level `u` is at most `2(1-ε)u`. -/
theorem same_signature_le {F G : Nat → Nat} {N : Nat} {levels : List Nat}
    {width : Nat → Nat} (growth : UnitGrowth G)
    (width_pos : ∀ u ∈ levels, 0 < width u)
    (cover : ∀ v, 0 < v → v ≤ N →
      ∃ u ∈ levels, u ≤ v ∧ v + 2*(width u - 1) ≤ 2*u)
    (equal : ∀ u ∈ levels, bucket F N u (width u) = bucket G N u (width u))
    {t : Nat} (ht : t ≤ N) (bounded : F t ≤ N) : F t ≤ 2*G t := by
  by_cases hz : F t = 0
  · simp [hz]
  obtain ⟨u, hu, hf, slack⟩ := cover (F t) (by omega) bounded
  obtain ⟨a, ha, hat⟩ := exists_hit ht hf
  have eq := equal u hu
  simp [bucket, ha] at eq
  cases hg : firstHit G N u with
  | none => simp [hg] at eq
  | some b =>
    simp [hg] at eq
    have lag := same_bucket_lag (width_pos u hu) eq
    have reach := (hit_spec hg).1
    have upper := growth b t
    omega

/-- Budget `d` gives time buckets of width about `u/d` at level `u`. -/
def widthAt (d u : Nat) : Nat := max 1 (u/d)

def nextLevel (d u : Nat) := max (u+1) ((2*(d-1)*u)/d)

def selectedLevels (N d : Nat) : Nat → Nat → List Nat
  | 0, _ => []
  | fuel+1, u => if N < u then [] else u :: selectedLevels N d fuel (nextLevel d u)

private theorem rounding_slack {d : Nat} (hd : 2 ≤ d) (u : Nat) :
    2*(widthAt d u - 1) ≤ u := by
  have p := Nat.mul_le_mul_right (u/d) hd
  have r := Nat.div_add_mod u d
  unfold widthAt
  by_cases h : u/d ≤ 1
  · rw [Nat.max_eq_left h]
    omega
  · rw [Nat.max_eq_right (by omega)]
    omega

private theorem upper_level {d : Nat} (hd : 2 ≤ d) (u : Nat) :
    nextLevel d u + 2*(widthAt d u - 1) ≤ 2*u+1 := by
  have algebra : 2*(d-1)*u + 2*u = d*(2*u) := by
    obtain ⟨k,rfl⟩ := Nat.exists_eq_add_of_le hd
    simp
    grind +ring
  have commute : d*(2*(u/d)) = 2*(d*(u/d)) := by grind +ring
  have trunc : (2*(d-1)*u)/d + 2*(u/d) ≤ 2*u := by
    apply Nat.le_of_mul_le_mul_left (c := d) _ (by omega)
    rw [Nat.mul_add, commute, ← algebra]
    have h1 := Nat.mul_div_le (2*(d-1)*u) d
    have h2 := Nat.mul_div_le u d
    omega
  have damp : widthAt d u - 1 ≤ u/d := by
    unfold widthAt
    by_cases h : u/d ≤ 1
    · rw [Nat.max_eq_left h]; omega
    · rw [Nat.max_eq_right (by omega)]; omega
  have slack := rounding_slack hd u
  unfold nextLevel
  by_cases h : (2*(d-1)*u)/d ≤ u+1
  · rw [Nat.max_eq_left h]; omega
  · rw [Nat.max_eq_right (by omega)]; omega

private theorem covers_from {d N : Nat} (hd : 2 ≤ d) {fuel u v : Nat}
    (huv : u ≤ v) (hN : v ≤ N) (hfuel : v < u + fuel) :
    ∃ a ∈ selectedLevels N d fuel u, a ≤ v ∧ v + 2*(widthAt d a-1) ≤ 2*a := by
  induction fuel generalizing u with
  | zero => omega
  | succ k ih =>
    have hN' : ¬ N < u := by omega
    simp only [selectedLevels, if_neg hN']
    have upper := upper_level hd u
    by_cases h : v < nextLevel d u
    · refine ⟨u, by simp, huv, ?_⟩
      omega
    · have step : u+1 ≤ nextLevel d u := Nat.le_max_left _ _
      obtain ⟨a, ha, hav, hh⟩ := ih (u := nextLevel d u) (by omega) (by omega)
      exact ⟨a, List.mem_cons_of_mem _ ha, hav, hh⟩

/-- Equal signatures from the concrete finite construction imply the two-sided
matching condition for every time on two binary prefix-count paths. -/
theorem matching_prefixCounts (word other : Nat → Bool) (N d : Nat) (hd : 2 ≤ d)
    (equal : ∀ u ∈ selectedLevels N d N 1,
      bucket (prefixCount word) N u (widthAt d u) = bucket (prefixCount other) N u (widthAt d u))
    {t : Nat} (ht : t ≤ N) :
    prefixCount word t ≤ 2*prefixCount other t ∧ prefixCount other t ≤ 2*prefixCount word t := by
  have cover : ∀ v, 0 < v → v ≤ N → ∃ u ∈ selectedLevels N d N 1,
      u ≤ v ∧ v + 2*(widthAt d u-1) ≤ 2*u := by
    intro v hv hvN
    exact covers_from hd hv hvN (by omega)
  have widths : ∀ u ∈ selectedLevels N d N 1, 0 < widthAt d u := by
    intro u _
    exact Nat.lt_of_lt_of_le (by decide : 0 < 1) (Nat.le_max_left 1 (u/d))
  have bounded (w : Nat → Bool) : prefixCount w t ≤ N := by
    have bound := (prefix_unitGrowth w) t 0
    simp [prefixCount] at bound
    omega
  exact ⟨same_signature_le (prefix_unitGrowth other) widths cover equal ht (bounded word),
    same_signature_le (prefix_unitGrowth word) widths cover (fun u hu => (equal u hu).symm) ht (bounded other)⟩

/-- Summing the reversed left profile, a common center bit, and the right profile
preserves the factor-two bound in each direction. -/
theorem add_wings {a b c d middle : Nat}
    (hab : a ≤ 2*b) (hba : b ≤ 2*a) (hcd : c ≤ 2*d) (hdc : d ≤ 2*c) :
    a + middle + c ≤ 2*(b + middle + d) ∧ b + middle + d ≤ 2*(a + middle + c) := by omega

end WindowCrossings
