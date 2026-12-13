def hit(t,label):
 if label in ('⚠ PANIC','Potwierdzono u kierownika') and t.locator('#finish').is_visible():
  t.locator('#understood').click()
 selectors={'Przyjechał':'.s0','Wysłano':'.s1','Przyjmuję prośbę':'.pending','Poproś o towar':'.s1'}
 if label in selectors and not t.locator('#modal').is_visible():
  t.locator('#tiles button'+selectors[label]).first.click()
 if label=='Wysłano':label='Wysłano na Listówkę'
 target=t.locator('dialog[open]').last if label in selectors or label in ('Wysłano na Listówkę','Zamknij') else t
 target.get_by_role('button',name=label,exact=True).first.click()
